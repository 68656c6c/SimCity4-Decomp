// flags: o1
// cGZPersistResourceManager (clsid 0x656B8F27, interface cIGZPersistResourceManager
// 0x656B8EFC; primary vtable 0x00AD89D0, cRZSystemService base at +4 with
// vtable 0x00AD899C, cRZUnknown base at +8 with 0x00AD8984): the resource
// manager. It keeps the registered resources, the object factories and a
// deque of database segments, each behind a critical section of its own.
// The interface follows gzcom-dll's cIGZPersistResourceManager; overloads are
// listed in the order the compiler lays them out (reversed per group), which
// the primary vtable confirms. Names marked (inferred) come from evidence.
#include <stddef.h>
#include <deque>
#include <list>
#include <algorithm>
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cGZPersistResourceKey.h"
#include "cRZCriticalSection.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZPersistDBSegment.h"
#include "cIGZPersistResource.h"
#include "cIGZPersistResourceFactory.h"
#include "cIGZPersistResourceKeyFilter.h"
#include "cIGZPersistResourceKeyList.h"
#include "cRZSystemService.h"
#include "cIGZPersistCacheStrategy.h"
#include "cIGZPersistResourceManager.h"
#include "tFactoryIterator.h"
#include "tTypeTable.h"
#include "cGZPersistResourceManager.h"

class cGZPersistResourceKeyFilter : public cIGZPersistResourceKeyFilter
{
public:
	cGZPersistResourceKeyFilter() : refCount(0) {}
	virtual ~cGZPersistResourceKeyFilter() {}

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool IsKeyIncluded(cGZPersistResourceKey const &key);

protected:
	uint32_t refCount;
};

class cGZPersistResourceKeyFilterByType : public cGZPersistResourceKeyFilter
{
public:
	cGZPersistResourceKeyFilterByType(uint32_t type) : type(type) {}
	virtual ~cGZPersistResourceKeyFilterByType() {}

	virtual bool IsKeyIncluded(cGZPersistResourceKey const &key);

protected:
	uint32_t type;
};

class cGZPersistResourceKeyList : public cIGZPersistResourceKeyList
{
public:
	cGZPersistResourceKeyList();
	virtual ~cGZPersistResourceKeyList() {}

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Insert(const cGZPersistResourceKey &key);
	virtual bool Insert(const cIGZPersistResourceKeyList &list);
	virtual bool Erase(const cGZPersistResourceKey &key);
	virtual bool EraseAll();
	virtual void EnumKeys(EnumKeysFunctionPtr pCallback, void *pContext) const;
	virtual bool IsPresent(const cGZPersistResourceKey &key) const;
	virtual uint32_t Size() const;
	virtual const cGZPersistResourceKey &GetKey(uint32_t index) const;

protected:
	static void InsertKeyCallback(const cGZPersistResourceKey &key, void *context);

	typedef std::deque<cGZPersistResourceKey> ResourceKeyDeque;
	uint32_t unknown04;      // +0x04
	uint32_t unknown08;
	uint32_t unknown0C;
	uint32_t unknown10;
	uint32_t refCount;       // +0x14
	ResourceKeyDeque keys;   // +0x18
};

// (the two hash tables of the factory bookkeeping: the object factory ids by
// resource type at +0x3C, the factories by id at +0x28; only lookups are
// called, so they are stood in for by their out-of-line members)
struct tFactoryNode
{
	tFactoryNode *next;   // +0x00
	uint32_t key;         // +0x04
	uint32_t value;       // +0x08
};

// Near miss: 0x00972B78 OpenDBRecord; the original selects the flags (3 or 1) with a
// compare and two pushes, this compile with setne/lea.
// Near miss: 0x00973EEB Shutdown; same calls, but the original copies the factory
// iterator out of a temporary at ebp-0x14 into one at ebp-8 (frame 0x2c);
// this compile allocates the two the other way round (frame 0x34).
#pragma code_seg(".text$00973EEB")
bool cGZPersistResourceManager::Shutdown()
{
	createLock.Lock();
	factoryLock.Lock();
	resourceLock.Lock();
	for (std::list<cIGZPersistCacheStrategy *>::iterator strategyIt = cacheStrategies.begin(); strategyIt != cacheStrategies.end(); ++strategyIt)
		(*strategyIt)->Shutdown();
	cacheStrategies.clear();
	createLock.Unlock();
	{
	tFactoryIterator tmp;
	factories.beginTo(&tmp);
	tFactoryIterator factoryIt = tmp;
	for (; factoryIt.node; factoryIt.Increment())
	{
		cIGZPersistResourceFactory *factory = (cIGZPersistResourceFactory *)factoryIt.node->value;
		if (factory)
			factory->Release();
	}
	factories.Clear();
	}
	factoryLock.Unlock();
	{
	std::deque<cIGZPersistDBSegment *>::iterator segmentIt = segments.begin();
	std::deque<cIGZPersistDBSegment *>::iterator segmentEnd = segments.end();
	for (; segmentIt != segmentEnd; ++segmentIt)
	{
		cIGZPersistDBSegment *segment = *segmentIt;
		if (segment)
			segment->Release();
	}
	}
	segments.clear();
	resourceLock.Unlock();
	return true;
}

#pragma code_seg()
