// flags: o1
// cGZPersistCacheStrategyBasic: constructor and garbage collection (companion to
// GZPersistCacheStrategyBasic.cpp).
// cGZPersistCacheStrategyBasic: the resource manager's default cache (vtable
// 0x00AD9428), a hash_map of resources by key with garbage collection of
// resources nobody else references. Layout and method set follow Scion;
// methods Scion's sources reproduce exactly are linked from Scion and only
// declared here.
#include <hash_map>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cIGZPersistResource.h"
#include "cIGZPersistResourceKeyFilter.h"
#include "cIGZPersistResourceKeyList.h"
#include "cGZPersistResourceKey.h"
#include "cIGZPersistCacheStrategy.h"
#include "cRZCriticalSection.h"

// (buckets by instance)
struct ResourceKeyHash
{
	size_t operator()(cGZPersistResourceKey const key) const { return key.instance; }
};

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

class cGZPersistCacheStrategyBasic : public cIGZPersistCacheStrategy
{
public:
	cGZPersistCacheStrategyBasic();   // 0x0097C613
	virtual ~cGZPersistCacheStrategyBasic();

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

	typedef std::hash_map<cGZPersistResourceKey, cIGZPersistResource *, ResourceKeyHash> ResourceCacheMap;

	cRZCriticalSection mainLock;                            // +0x04
	ResourceCacheMap cacheMap;                              // +0x0C
	cRZCriticalSection gcLock;                              // +0x20 (also guards refCount)
	int32_t ticksSinceLastGC;                               // +0x28
	bool isGCActive;                                        // +0x2C
	cRZAutoRefCount<cIGZPersistResourceKeyFilter> keyFilter;   // +0x30
	uint32_t refCount;                                      // +0x34
};

#pragma code_seg(".text$0097C613")
cGZPersistCacheStrategyBasic::cGZPersistCacheStrategyBasic() : ticksSinceLastGC(0), isGCActive(false), refCount(0)
{
}
#pragma code_seg()
