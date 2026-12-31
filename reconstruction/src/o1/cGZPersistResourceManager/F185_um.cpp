// flags: o1
// More cGZPersistResourceManager methods (companion to GZPersistResourceManager.cpp):
// object factory and cache strategy registration.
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
#include "cRZSystemService.h"
#include "cIGZPersistResourceManager.h"
#include "cIGZPersistCacheStrategy.h"
#include "cIGZPersistResourceKeyFilter.h"
#include "cIGZPersistResourceKeyList.h"
#include "tTypeTable.h"

// (the two hash tables of the factory bookkeeping: the object factory ids by
// resource type at +0x3C, the factories by id at +0x28; only lookups are
// called, so they are stood in for by their out-of-line members)
struct tFactoryNode
{
	tFactoryNode *next;   // +0x00
	uint32_t key;         // +0x04
	uint32_t value;       // +0x08
};

struct tFactoryIterator
{
	tFactoryNode *node;
	void *table;
	tFactoryIterator() {}
	tFactoryIterator(tFactoryNode *n, void *t) : node(n), table(t) {}
	tFactoryIterator(const tFactoryIterator &o) : node(o.node), table(o.table) {}
	void Increment();   // 0x00969127
};

struct tPair { uint32_t first, second; };

class tFactoryTable
{
public:
	tFactoryNode *Find(const uint32_t &id);   // 0x00968CD9
	tFactoryIterator Insert(const tPair &pair);  // 0x0097420D
	void Erase(tFactoryIterator it);          // 0x0092DC3A
	tFactoryIterator begin();                 // 0x0097C081
	void Clear();                             // 0x0097C1A2
	uint32_t storage[4];
	uint32_t count;                           // +0x10
};

class cGZPersistResourceManager : public cIGZPersistResourceManager, public cRZSystemService
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Shutdown();
	virtual bool OnIdle(uint32_t totalIdleFrames);

	virtual bool GetResource(const cGZPersistResourceKey &key, uint32_t riid, void **ppv, uint32_t unknown1, cIGZUnknown *unknown2);
	virtual bool GetPrivateResource(const cGZPersistResourceKey &key, uint32_t riid, void **ppv, uint32_t unknown1, cIGZUnknown *unknown2);
	virtual bool GetNewResource(const cGZPersistResourceKey &key, uint32_t riid, void **ppv, uint32_t unknown1, cIGZUnknown *unknown2);
	virtual bool GetNewResource(uint32_t type, uint32_t riid, void **ppv, uint32_t unknown1, cIGZUnknown *unknown2);
	virtual bool RegisterResource(const cGZPersistResourceKey &key, cIGZPersistResource &resource);
	virtual bool RegisterResource(cIGZPersistResource *resource);
	virtual bool UnregisterResource(const cGZPersistResourceKey &key);
	virtual bool HasRegisteredResource(const cGZPersistResourceKey &key);
	virtual bool Save(const cGZPersistResourceKey &key, cIGZPersistDBSegment *segment);
	virtual bool Save(cIGZPersistResourceKeyList *list, cIGZPersistDBSegment *segment);
	virtual bool SaveResource(cIGZPersistResource *resource, const cGZPersistResourceKey &key, cIGZPersistDBSegment *segment);
	virtual bool TestForKey(const cGZPersistResourceKey &key);
	virtual uint32_t GetResourceList(cIGZPersistResourceKeyList **list, cIGZPersistResourceKeyFilter *filter);
	virtual uint32_t GetResourceListForType(cIGZPersistResourceKeyList **list, uint32_t type);
	virtual uint32_t GetAvailableResourceList(cIGZPersistResourceKeyList **list, cIGZPersistResourceKeyFilter *filter);
	virtual uint32_t GetAvailableResourceListForType(cIGZPersistResourceKeyList **list, uint32_t type);
	virtual bool RegisterObjectFactory(uint32_t type, uint32_t unknown, cIGZPersistResourceFactory *factory);
	virtual bool UnregisterObjectFactory(cIGZPersistResourceFactory *factory);
	virtual bool FindObjectFactory(cIGZPersistResource *resource, cIGZPersistResourceFactory **factory);
	virtual bool FindObjectFactory(const cGZPersistResourceKey &key, cIGZPersistResourceFactory **factory);
	virtual bool FindObjectFactory(uint32_t type, cIGZPersistResourceFactory **factory);
	virtual uint32_t GetFactoryCount();
	virtual cIGZPersistResourceFactory *GetFactoryByIndex(uint32_t index);
	virtual bool RegisterDBSegment(cIGZPersistDBSegment &segment);
	virtual bool RegisterDBSegmentFront(cIGZPersistDBSegment &segment);
	virtual bool RegisterDBSegmentBack(cIGZPersistDBSegment &segment);
	virtual bool UnregisterDBSegment(cIGZPersistDBSegment &segment);
	virtual bool TestDBSegment(cIGZPersistDBSegment &segment);
	virtual bool FindDBSegment(const cGZPersistResourceKey &key, cIGZPersistDBSegment **segment);
	virtual bool FindDBSegment(uint32_t segmentID, cIGZPersistDBSegment **segment);
	virtual uint32_t GetSegmentCount();
	virtual cIGZPersistDBSegment *GetSegmentByIndex(uint32_t index);
	virtual uint32_t EnumerateDBSegments(cIGZPersistDBSegment **segments, uint32_t *count);
	virtual void EnumerateDBSegments(bool (__cdecl *callback)(cIGZPersistDBSegment *, void *), void *context);
	virtual bool OpenDBRecord(const cGZPersistResourceKey &key, cIGZPersistDBRecord **record, bool writable);
	virtual bool CloseDBRecord(const cGZPersistResourceKey &key, cIGZPersistDBRecord **record);
	virtual bool AddCacheStrategy(cIGZPersistCacheStrategy *strategy);
	virtual bool RemoveCacheStrategy(cIGZPersistCacheStrategy *strategy);
	virtual bool IsGarbageCollectionActive();
	virtual void SetGarbageCollectionActive(bool active);
	virtual bool ForceGarbageCollection();

	// (inferred names for the four helpers behind the public calls)
	virtual bool RegisterResourceInternal(const cGZPersistResourceKey &key, cIGZPersistResource *resource);
	virtual bool CreateResourceInternal(const cGZPersistResourceKey *key, uint32_t riid, void **ppv, uint32_t unknown1, cIGZUnknown *unknown2);
	virtual bool GetResourceInternal(const cGZPersistResourceKey &key, uint32_t riid, void **ppv, uint32_t unknown1, cIGZUnknown *unknown2);
	virtual bool ReadResourceFromSegment(const cGZPersistResourceKey &key, cIGZPersistResourceFactory *factory, cIGZPersistDBSegment *segment, uint32_t riid, void **ppv, uint32_t unknown1, cIGZUnknown *unknown2);

	// (inferred names)
	uint32_t AllocateNewResourceInstance();   // 0x00972FF2
	uint32_t GetNewResourceGroup();           // 0x00973023

protected:
	cRZCriticalSection factoryLock;   // +0x20
	tFactoryTable factories;          // +0x28
	tTypeTable factoryTypes;          // +0x3C
	cRZCriticalSection resourceLock;  // +0x50
	std::deque<cIGZPersistDBSegment *> segments;   // +0x58
	cRZCriticalSection createLock;    // +0x80
	std::list<cRZAutoRefCount<cIGZPersistCacheStrategy> > cacheStrategies;   // +0x88
	cRZCriticalSection cacheLock;     // +0x8C
	uint32_t nextNewInstance;         // +0x94
	uint32_t newResourceGroup;        // +0x98
};

#pragma code_seg(".text$00973FD6")
bool cGZPersistResourceManager::UnregisterObjectFactory(cIGZPersistResourceFactory *factory)
{
	cRZCriticalSectionHolder lock(factoryLock);
	bool result;
	*(volatile bool *)&result = false;
	tFactoryNode *node;
	while ((node = factories.Find(*(const uint32_t *)&factory)) != 0)
	{
		result = true;
		((cIGZUnknown *)node->value)->Release();
		factories.Erase(tFactoryIterator(node, &factories));
	}
	return result;
}

#pragma code_seg()
