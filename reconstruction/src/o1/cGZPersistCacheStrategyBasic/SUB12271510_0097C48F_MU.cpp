// flags: o1
// cGZPersistCacheStrategyBasic_0097C48F: the resource manager's default cache (vtable
// 0x00AD9428), a hash_map of resources by key with garbage collection of
// resources nobody else references. Layout and method set follow Scion;
// methods Scion's sources reproduce exactly are linked from Scion and only
// declared here.
#include <hash_map>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

struct cGZPersistResourceKey
{
	cGZPersistResourceKey(cGZPersistResourceKey const &other)
	{
		type = other.type;
		group = other.group;
		instance = other.instance;
	}
	bool operator==(cGZPersistResourceKey const &other) const;   // 0x00431180

	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

// (buckets by instance)
struct ResourceKeyHash_0097C48F
{
	size_t operator()(cGZPersistResourceKey const key) const { return key.instance; }
};

class cIGZPersistResource_0097C48F : public cIGZUnknown
{
public:
	virtual cGZPersistResourceKey GetKey_0097C48F() const = 0;
	virtual void SetKey_0097C48F(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t GetType_0097C48F() const = 0;
	virtual uint32_t GetGroup_0097C48F() const = 0;
	virtual uint32_t GetInstance_0097C48F() const = 0;
	virtual void SetType_0097C48F(uint32_t value) = 0;
	virtual void SetGroup_0097C48F(uint32_t value) = 0;
	virtual void SetInstance_0097C48F(uint32_t value) = 0;
	virtual uint32_t GetRefCount() = 0;
};

class cIGZPersistResourceKeyFilter_0097C48F : public cIGZUnknown
{
public:
	virtual bool IsKeyIncluded_0097C48F(cGZPersistResourceKey const &key) = 0;
};

class cGZPersistResourceKeyFilter_0097C48F : public cIGZPersistResourceKeyFilter_0097C48F
{
public:
	cGZPersistResourceKeyFilter_0097C48F() : refCount(0) {}
	virtual ~cGZPersistResourceKeyFilter_0097C48F() {}

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool IsKeyIncluded_0097C48F(cGZPersistResourceKey const &key);

protected:
	uint32_t refCount;
};

class cGZPersistResourceKeyFilterByType_0097C48F : public cGZPersistResourceKeyFilter_0097C48F
{
public:
	cGZPersistResourceKeyFilterByType_0097C48F(uint32_t type) : type(type) {}
	virtual ~cGZPersistResourceKeyFilterByType_0097C48F() {}

	virtual bool IsKeyIncluded_0097C48F(cGZPersistResourceKey const &key);

protected:
	uint32_t type;
};

class cIGZPersistResourceKeyList_0097C48F : public cIGZUnknown
{
public:
	virtual bool Insert(cGZPersistResourceKey const &key) = 0;
	virtual bool Insert(cIGZPersistResourceKeyList_0097C48F const &list) = 0;
};

class cIGZCriticalSection
{
public:
	virtual uint32_t Release() = 0;
	virtual uint32_t Lock() = 0;
	virtual uint32_t Unlock() = 0;
	virtual uint32_t TryLock() = 0;
	virtual uint32_t IsValid() = 0;
	virtual uint32_t IsLocked() = 0;
};

class cRZCriticalSection : public cIGZCriticalSection
{
public:
	cRZCriticalSection();
	virtual ~cRZCriticalSection();

	virtual uint32_t Release();
	virtual uint32_t Lock();
	virtual uint32_t Unlock();
	virtual uint32_t TryLock();
	virtual uint32_t IsValid();
	virtual uint32_t IsLocked();

protected:
	virtual uint32_t GetCriticalSectionHandle(void *handleOut);

private:
	void *data;
};

class cRZCriticalSectionHolder
{
public:
	cRZCriticalSectionHolder(cRZCriticalSection &ref) : criticalSection(ref)
	{
		criticalSection.Lock();
	}
	virtual ~cRZCriticalSectionHolder()
	{
		criticalSection.Unlock();
	}

private:
	cRZCriticalSection &criticalSection;
};

class cIGZPersistCacheStrategy_0097C48F : public cIGZUnknown
{
public:
	virtual void Init() = 0;
	virtual void Shutdown() = 0;
	virtual void SetKeyFilter_0097C48F(cIGZPersistResourceKeyFilter_0097C48F *filter) = 0;
	virtual cIGZPersistResourceKeyFilter_0097C48F *GetKeyFilter_0097C48F() = 0;
	virtual bool GetResource_0097C48F(cGZPersistResourceKey const &key, cIGZPersistResource_0097C48F **outPtr) = 0;
	virtual bool CacheResource_0097C48F(cGZPersistResourceKey const &key, cIGZPersistResource_0097C48F &resource) = 0;
	virtual bool UncacheResource_0097C48F(cGZPersistResourceKey const &key) = 0;
	virtual bool HasCachedResource_0097C48F(cGZPersistResourceKey const &key) = 0;
	virtual bool CanCacheResource_0097C48F(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t GetCachedResourceList_0097C48F(cIGZPersistResourceKeyList_0097C48F *list, cIGZPersistResourceKeyFilter_0097C48F *filter) = 0;
	virtual uint32_t GetCachedResourceListForType_0097C48F(cIGZPersistResourceKeyList_0097C48F *list, uint32_t type) = 0;
	virtual bool OnIdle_0097C48F(uint32_t elapsed) = 0;
	virtual bool IsGarbageCollectionActive_0097C48F() = 0;
	virtual void SetGarbageCollectionActive_0097C48F(bool active) = 0;
	virtual bool ForceGarbageCollection_0097C48F() = 0;
	virtual void FlushCache_0097C48F() = 0;
};

class cGZPersistCacheStrategyBasic_0097C48F : public cIGZPersistCacheStrategy_0097C48F
{
public:
	virtual ~cGZPersistCacheStrategyBasic_0097C48F();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void Init();
	virtual void Shutdown();
	virtual void SetKeyFilter_0097C48F(cIGZPersistResourceKeyFilter_0097C48F *filter);
	virtual cIGZPersistResourceKeyFilter_0097C48F *GetKeyFilter_0097C48F();
	virtual bool GetResource_0097C48F(cGZPersistResourceKey const &key, cIGZPersistResource_0097C48F **outPtr);
	virtual bool CacheResource_0097C48F(cGZPersistResourceKey const &key, cIGZPersistResource_0097C48F &resource);
	virtual bool UncacheResource_0097C48F(cGZPersistResourceKey const &key);
	virtual bool HasCachedResource_0097C48F(cGZPersistResourceKey const &key);
	virtual bool CanCacheResource_0097C48F(cGZPersistResourceKey const &key);
	virtual uint32_t GetCachedResourceList_0097C48F(cIGZPersistResourceKeyList_0097C48F *list, cIGZPersistResourceKeyFilter_0097C48F *filter);
	virtual uint32_t GetCachedResourceListForType_0097C48F(cIGZPersistResourceKeyList_0097C48F *list, uint32_t type);
	virtual bool OnIdle_0097C48F(uint32_t elapsed);
	virtual bool IsGarbageCollectionActive_0097C48F();
	virtual void SetGarbageCollectionActive_0097C48F(bool active);
	virtual bool ForceGarbageCollection_0097C48F();
	virtual void FlushCache_0097C48F();

protected:
	virtual bool GarbageCollect();

	typedef std::hash_map<cGZPersistResourceKey, cIGZPersistResource_0097C48F *, ResourceKeyHash_0097C48F> ResourceCacheMap_0097C48F;

	cRZCriticalSection mainLock;                            // +0x04
	ResourceCacheMap_0097C48F cacheMap;                              // +0x0C
	cRZCriticalSection gcLock;                              // +0x20 (also guards refCount)
	int32_t ticksSinceLastGC;                               // +0x28
	bool isGCActive;                                        // +0x2C
	cRZAutoRefCount<cIGZPersistResourceKeyFilter_0097C48F> keyFilter;   // +0x30
	uint32_t refCount;                                      // +0x34
};

#pragma code_seg(".text$0097C48F")
bool cGZPersistCacheStrategyBasic_0097C48F::GarbageCollect()
{
	cRZCriticalSectionHolder lock(mainLock);
	uint32_t releasedCount = 0;
	for (ResourceCacheMap_0097C48F::iterator it = cacheMap.begin(); it != cacheMap.end();)
	{
		cIGZPersistResource_0097C48F *resource = it->second;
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
