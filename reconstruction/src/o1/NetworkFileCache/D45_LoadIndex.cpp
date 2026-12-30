// flags: o1
// More methods of the browser disk cache (see src/o1/NetCache.cpp; names inferred).
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"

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

struct sCacheBuf
{
	char *data;
	unsigned size;
	unsigned short refs;
	unsigned Release();   // 0x008FC3C3
};

struct sCacheHash
{
	unsigned operator()(const cRZString &s) const;   // 0x008FC450
};

struct sCacheEq
{
	bool operator()(const cRZString &a, const cRZString &b) const;   // 0x0063C020
};

// value of the cache's hash table (0x30 bytes; names inferred)
struct sCacheEntry
{
	sCacheEntry() {}
	sCacheEntry(const sCacheEntry &o);             // 0x008FC92D
	sCacheEntry &operator=(const sCacheEntry &o);  // 0x008FCD0A

	cRZString name;
	sCacheBuf *buf;
	int a18, a1c, a20, a24, a28, a2c;
};

#include <hash_map>
typedef std::hash_map<cRZString, sCacheEntry, sCacheHash, sCacheEq> tCacheMap;

// the browser's disk cache ("Maxis Network Cache\"; vtable 0x00ACD418, names inferred)
class cNetCache
{
public:
	virtual ~cNetCache();                               // slot 0
	virtual bool Init();                                // slot 1
	virtual bool Shutdown();                            // slot 2   0x008FD3D9
	virtual void V3();
	virtual unsigned Release();                         // slot 4   0x008FC3EF
	virtual bool GetCacheDir(cRZString &out);           // slot 5   0x008FCC18
	virtual bool SetCacheDir(const cRZString &dir);     // slot 6   0x008FCC2A
	virtual bool GetCacheName(cRZString &out);          // slot 7   0x008FCC87
	virtual bool SetCacheName(const cRZString &name);   // slot 8   0x008FCC99
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual bool IsFresh(const cRZString &key);         // slot 12  0x008FD0DC
	virtual bool HasData(const cRZString &key);         // slot 13  0x008FD145
	virtual bool HasName(const cRZString &key);         // slot 14  0x008FD1B4
	virtual void V15();
	virtual bool GetCachedDataAsFile(int key, cBrowserStr *out);
	virtual bool GetEntryPtr(const cRZString &key, sCacheEntry **out);   // slot 17  0x008FC5B3
	virtual bool Lookup(const cRZString &key, sCacheEntry *out);         // slot 18  0x008FD227
	virtual bool ForceCachedDataIntoFile(int key);
	virtual int GetA18(const cRZString *key);
	virtual int GetA24(const cRZString *key);
	virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
	virtual bool V26(int key, sCacheEntry *e);

	bool RemoveFile(const sCacheEntry &e);   // 0x008FC669
	void FlushIndex();    // 0x008FC9B1
	void ClearAll();      // 0x008FD2CC

	char pad04;           // +4 (initialized flag)
	unsigned refs;        // +8
	cRZString dir;        // +0xC
	cRZString name;       // +0x20
	tCacheMap map;        // +0x34
	int defA, defB, defTtl;   // +0x48, +0x4c, +0x50
	unsigned c54, c58;
	bool GetCachedDataAsData(int key, sCacheBuf **out);   // 0x008FD3F6 (slot 15)
	bool Drop(const cRZString &key);        // 0x008FD69C
	cNetCache();                            // 0x008FD389
	bool ScanDir();                         // 0x008FC6E0
	bool Init2();                           // 0x008FDDE8
	bool LoadIndex();                       // 0x008FDD39
	bool FlushIndexX();                     // 0x008FC9B1
	bool MakeName(cRZString *url, cRZString *outName);   // 0x008FCD49
	bool MakePath(cRZString *url, cRZString *out, const cRZString *dirp);   // 0x008FCEEB
	bool AddEntry(const cRZString *key, void *data, unsigned size, bool copy, bool flag, int ttl);   // 0x008FD998
	void PurgeExpired();                    // 0x008FD258
	bool WriteBuf(const cRZString *name, const void *data, unsigned n);   // 0x008FC7D7
	int FileSize(const cRZString *name);    // 0x008FC887

};

#pragma code_seg(".text$008FDD39")
bool cNetCache::LoadIndex()
{
	cRZIniFile ini(*static_cast<std::string *>(const_cast<cRZString *>(&dir)) + *static_cast<std::string *>(const_cast<cRZString *>(&name)));
	cRZString key(G_B16148);
	return ini.EnumEntries(key, CacheEnumCB, this);
}
#pragma code_seg()

