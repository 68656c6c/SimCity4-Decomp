// flags: o1
// cGZPersistCacheStrategyBasic_0097C48F: the resource manager's default cache (vtable
// 0x00AD9428), a hash_map of resources by key with garbage collection of
// resources nobody else references. Layout and method set follow Scion;
// methods Scion's sources reproduce exactly are linked from Scion and only
// declared here.
#include <hash_map>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cGZPersistResourceKey.h"
#include "cRZCriticalSection.h"
#include "cIGZPersistResource.h"
#include "cIGZPersistResourceKeyFilter.h"
#include "cIGZPersistResourceKeyList.h"
#include "cIGZPersistCacheStrategy.h"

// (buckets by instance)
struct ResourceKeyHash_0097C48F
{
	size_t operator()(cGZPersistResourceKey const key) const { return key.instance; }
};

class cGZPersistResourceKeyFilter_0097C48F : public cIGZPersistResourceKeyFilter
{
public:
	cGZPersistResourceKeyFilter_0097C48F() : refCount(0) {}
	virtual ~cGZPersistResourceKeyFilter_0097C48F() {}

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool IsKeyIncluded(const cGZPersistResourceKey &key);

protected:
	uint32_t refCount;
};

class cGZPersistResourceKeyFilterByType_0097C48F : public cGZPersistResourceKeyFilter_0097C48F
{
public:
	cGZPersistResourceKeyFilterByType_0097C48F(uint32_t type) : type(type) {}
	virtual ~cGZPersistResourceKeyFilterByType_0097C48F() {}

	virtual bool IsKeyIncluded(const cGZPersistResourceKey &key);

protected:
	uint32_t type;
};

class cGZPersistCacheStrategyBasic_0097C48F : public cIGZPersistCacheStrategy
{
public:
	virtual ~cGZPersistCacheStrategyBasic_0097C48F();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void Init();
	virtual void Shutdown();
	virtual void SetKeyFilter(cIGZPersistResourceKeyFilter *filter);
	virtual cIGZPersistResourceKeyFilter *GetKeyFilter();
	virtual bool GetResource(cGZPersistResourceKey const &key, cIGZPersistResource **outPtr);
	virtual bool CacheResource(cGZPersistResourceKey const &key, cIGZPersistResource &resource);
	virtual bool UncacheResource(cGZPersistResourceKey const &key);
	virtual bool HasCachedResource(cGZPersistResourceKey const &key);
	virtual bool CanCacheResource(cGZPersistResourceKey const &key);
	virtual uint32_t GetCachedResourceList(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);
	virtual uint32_t GetCachedResourceListForType(cIGZPersistResourceKeyList *list, uint32_t type);
	virtual bool OnIdle(uint32_t elapsed);
	virtual bool IsGarbageCollectionActive();
	virtual void SetGarbageCollectionActive(bool active);
	virtual bool ForceGarbageCollection();
	virtual void FlushCache();

protected:
	virtual bool GarbageCollect();

	typedef std::hash_map<cGZPersistResourceKey, cIGZPersistResource *, ResourceKeyHash_0097C48F> ResourceCacheMap_0097C48F;

	cRZCriticalSection mainLock;                            // +0x04
	ResourceCacheMap_0097C48F cacheMap;                              // +0x0C
	cRZCriticalSection gcLock;                              // +0x20 (also guards refCount)
	int32_t ticksSinceLastGC;                               // +0x28
	bool isGCActive;                                        // +0x2C
	cRZAutoRefCount<cIGZPersistResourceKeyFilter> keyFilter;   // +0x30
	uint32_t refCount;                                      // +0x34
};

#pragma code_seg(".text$0097C48F")
bool cGZPersistCacheStrategyBasic_0097C48F::GarbageCollect()
{
	cRZCriticalSectionHolder lock(mainLock);
	uint32_t releasedCount = 0;
	for (ResourceCacheMap_0097C48F::iterator it = cacheMap.begin(); it != cacheMap.end();)
	{
		cIGZPersistResource *resource = it->second;
		if (resource)
		{
			if (resource->GetRefCount() <= 1)
			{
				++releasedCount;
				resource->Release();
				it->second = NULL;
				ResourceCacheMap_0097C48F::iterator current = it;
				++it;
				cacheMap.erase(current);
			}
			else
				++it;
		}
		else
		{
			ResourceCacheMap_0097C48F::iterator current = it;
			++it;
			cacheMap.erase(current);
		}
	}
	return releasedCount != 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
