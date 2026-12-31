#ifndef SC4_CIGZPERSISTCACHESTRATEGY_H
#define SC4_CIGZPERSISTCACHESTRATEGY_H

#include "gzcom.h"

struct cGZPersistResourceKey;
class cIGZPersistResource;
class cIGZPersistResourceKeyFilter;
class cIGZPersistResourceKeyList;

class cIGZPersistCacheStrategy : public cIGZUnknown
{
public:
	virtual void Init() = 0;
	virtual void Shutdown() = 0;
	virtual void SetKeyFilter(cIGZPersistResourceKeyFilter *filter) = 0;
	virtual cIGZPersistResourceKeyFilter *GetKeyFilter() = 0;
	virtual bool GetResource(cGZPersistResourceKey const &key, cIGZPersistResource **outPtr) = 0;
	virtual bool CacheResource(cGZPersistResourceKey const &key, cIGZPersistResource &resource) = 0;
	virtual bool UncacheResource(cGZPersistResourceKey const &key) = 0;
	virtual bool HasCachedResource(cGZPersistResourceKey const &key) = 0;
	virtual bool CanCacheResource(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t GetCachedResourceList(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter) = 0;
	virtual uint32_t GetCachedResourceListForType(cIGZPersistResourceKeyList *list, uint32_t type) = 0;
	virtual bool OnIdle(uint32_t elapsed) = 0;
	virtual bool IsGarbageCollectionActive() = 0;
	virtual void SetGarbageCollectionActive(bool active) = 0;
	virtual bool ForceGarbageCollection() = 0;
	virtual void FlushCache() = 0;
};

#endif
