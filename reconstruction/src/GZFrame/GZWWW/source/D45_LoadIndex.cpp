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

extern "C" const char *G_B16148;
extern "C" const char *G_B1614C;
extern "C" const char *G_B16150;
extern "C" const char *G_B16144;
void CacheEnumCB(cRZString *key, cRZString *value, void *ctx);   // 0x008FDB0D
// cRZIniFile: 0x0091CEE3
// cRZIniFile: 0x0091CDE3
// cRZIniFile: 0x0091D168
// cRZIniFile: 0x0091D91C

#include <hash_map>
#include "cRZIniFile.h"
typedef std::hash_map<cRZString, sCacheEntry, sCacheHash, sCacheEq> tCacheMap;

#pragma code_seg(".text$008FDD39")
bool NetworkFileCache::ReadCacheIniFile()
{
	cRZIniFile ini(*static_cast<std::string *>(const_cast<cRZString *>(&dir)) + *static_cast<std::string *>(const_cast<cRZString *>(&name)));
	cRZString key(G_B16148);
	return ini.EnumEntries(key, CacheEnumCB, this);
}
#pragma code_seg()

