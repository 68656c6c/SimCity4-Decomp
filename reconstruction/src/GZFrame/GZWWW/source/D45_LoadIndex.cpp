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
class cRZIniFile
{
public:
	cRZIniFile(const cRZString &path);      // 0x0091CEE3
	virtual ~cRZIniFile();                  // 0x0091CDE3
	virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
	virtual bool WriteEntry(const cRZString &section, const cRZString &key, const cRZString &value);   // 0x0091D168
	virtual bool EnumEntries(const cRZString &section, void (*callback)(cRZString *, cRZString *, void *), void *context);   // 0x0091D91C
private:
	uint8_t data[0x3c - 4];
};

#include <hash_map>
typedef std::hash_map<cRZString, sCacheEntry, sCacheHash, sCacheEq> tCacheMap;

#pragma code_seg(".text$008FDD39")
bool NetworkFileCache::ReadCacheIniFile()
{
	cRZIniFile ini(*static_cast<std::string *>(const_cast<cRZString *>(&dir)) + *static_cast<std::string *>(const_cast<cRZString *>(&name)));
	cRZString key(G_B16148);
	return ini.EnumEntries(key, CacheEnumCB, this);
}
#pragma code_seg()

