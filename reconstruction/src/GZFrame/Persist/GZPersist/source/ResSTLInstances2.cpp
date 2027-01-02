// flags: o1
// hash_map<resource key, resource*> instances of the cache strategy (found by tsweep) (companion to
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

template class std::hash_map<cGZPersistResourceKey, cIGZPersistResource *, ResourceKeyHash>;
// @place 0097C049 ?_M_find@?$hashtable@U?$pair@$$CBUcGZPersistResourceKey@@PAVcIGZPersistResource@@@_STL@@UcGZPersistResourceKey@@UResourceKeyHash@@U?$_Select1st@U?$pair@$$CBUcGZPersistResourceKey@@PAVcIGZPersistResource@@@_STL@@@2@U?$equal_to@UcGZPersistResourceKey@@@2@V?$allocator@U?$pair@$$CBUcGZPersistResourceKey@@PAVcIGZPersistResource@@@_STL@@@2@@_STL@@ABEPAU?$_Hashtable_node@U?$pair@$$CBUcGZPersistResourceKey@@PAVcIGZPersistResource@@@_STL@@@2@ABUcGZPersistResourceKey@@@Z
// @place 0097E4B6 ?erase@?$hashtable@U?$pair@$$CBUcGZPersistResourceKey@@PAVcIGZPersistResource@@@_STL@@UcGZPersistResourceKey@@UResourceKeyHash@@U?$_Select1st@U?$pair@$$CBUcGZPersistResourceKey@@PAVcIGZPersistResource@@@_STL@@@2@U?$equal_to@UcGZPersistResourceKey@@@2@V?$allocator@U?$pair@$$CBUcGZPersistResourceKey@@PAVcIGZPersistResource@@@_STL@@@2@@_STL@@QAEIABUcGZPersistResourceKey@@@Z
// @place 0097E552 ?_M_insert@?$hashtable@U?$pair@$$CBUcGZPersistResourceKey@@PAVcIGZPersistResource@@@_STL@@UcGZPersistResourceKey@@UResourceKeyHash@@U?$_Select1st@U?$pair@$$CBUcGZPersistResourceKey@@PAVcIGZPersistResource@@@_STL@@@2@U?$equal_to@UcGZPersistResourceKey@@@2@V?$allocator@U?$pair@$$CBUcGZPersistResourceKey@@PAVcIGZPersistResource@@@_STL@@@2@@_STL@@QAEAAU?$pair@$$CBUcGZPersistResourceKey@@PAVcIGZPersistResource@@@2@ABU32@@Z
// @place 0097E80A ??A?$hash_map@UcGZPersistResourceKey@@PAVcIGZPersistResource@@UResourceKeyHash@@U?$equal_to@UcGZPersistResourceKey@@@_STL@@V?$allocator@U?$pair@$$CBUcGZPersistResourceKey@@PAVcIGZPersistResource@@@_STL@@@5@@_STL@@QAEAAPAVcIGZPersistResource@@ABUcGZPersistResourceKey@@@Z
