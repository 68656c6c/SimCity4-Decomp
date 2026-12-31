// flags: o1
// More methods of the browser disk cache (see src/o1/NetCache.cpp; names inferred).
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"
#include "NetworkFileCache.h"

struct cBrowserStr
{
	uint8_t data[0x14];
	__forceinline cBrowserStr() { Construct(); }
	__forceinline ~cBrowserStr() { reinterpret_cast<cRZString *>(this)->cRZString::~cRZString(); }
	void Construct();   // 0x00578390
};

#include <hash_map>
typedef std::hash_map<cRZString, sCacheEntry, sCacheHash, sCacheEq> tCacheMap;

#pragma code_seg(".text$008FC405")
int NetworkFileCache::GetA18(const cRZString *key)
{
	sCacheEntry *e;
	if (GetEntryPtr(*key, &e))
		return e->a18;
	return 0;
}

#pragma code_seg(".text$008FC426")
int NetworkFileCache::GetA24(const cRZString *key)
{
	sCacheEntry *e;
	if (GetEntryPtr(*key, &e))
		return e->a24;
	return 0;
}

#pragma code_seg(".text$008FC613")
bool NetworkFileCache::ForceCachedDataIntoFile(int key)
{
	cBrowserStr tmp;
	return GetCachedDataAsFile(key, &tmp);
}
#pragma code_seg()
