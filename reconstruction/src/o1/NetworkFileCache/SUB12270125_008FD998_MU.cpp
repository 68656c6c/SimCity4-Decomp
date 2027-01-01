// flags: o1
// NetworkFileCache::AddNewCachedData (class tables): keeps a block of memory under a key
// in the browser's cache, as a copy when asked to; ttl -1 takes the default life time (names inferred).
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"
#include "sCacheBuf.h"
extern "C" long __cdecl time(long *t);

struct sCacheHash_008FD998
{
	unsigned operator()(const cRZString &s) const;   // 0x008FC450
};

struct sCacheEq_008FD998
{
	bool operator()(const cRZString &a, const cRZString &b) const;   // 0x0063C020
};

// value of the cache's hash table (0x30 bytes; names inferred)
struct sCacheEntry_008FD998
{
	sCacheEntry_008FD998() {}
	sCacheEntry_008FD998 &operator=(const sCacheEntry_008FD998 &o);  // 0x008FCD0A

	cRZString name;
	sCacheBuf *buf;
	int a18, a1c, a20, a24, a28, a2c;
};
#include <hash_map>
typedef std::hash_map<cRZString, sCacheEntry_008FD998, sCacheHash_008FD998, sCacheEq_008FD998> tCacheMap_008FD998;

// the browser's disk cache ("Maxis Network Cache\"; vtable 0x00ACD418, names inferred)
class NetworkFileCache_008FD998
{
public:
	virtual ~NetworkFileCache_008FD998();                               // slot 0
	virtual bool Init();                                // slot 1
	virtual bool Shutdown();                            // slot 2   0x008FD3D9
	virtual void V3_008FD998();
	virtual unsigned Release();                         // slot 4   0x008FC3EF
	virtual bool GetCacheDirectory_008FD998(cRZString &out);     // slot 5   0x008FCC18
	virtual bool SetCacheDirectory_008FD998(const cRZString &dir);   // slot 6   0x008FCC2A
	virtual bool GetCacheIniFileName_008FD998(cRZString &out);   // slot 7   0x008FCC87
	virtual bool SetCacheIniFileName_008FD998(const cRZString &name);   // slot 8   0x008FCC99
	virtual void V9_008FD998();
	virtual void V10_008FD998();
	virtual void V11_008FD998();
	virtual bool IsCachedDataPresent_008FD998(const cRZString &key);   // slot 12  0x008FD0DC
	virtual bool IsCachedDataPresentAsRAMData_008FD998(const cRZString &key);   // slot 13  0x008FD145
	virtual bool IsCachedDataPresentAsFileData_008FD998(const cRZString &key);   // slot 14  0x008FD1B4
	virtual void V15_008FD998();
	virtual void V16_008FD998();
	virtual bool GetCachedFileInfo_008FD998(const cRZString &key, sCacheEntry_008FD998 **out);   // slot 17  0x008FC5B3
	virtual bool GetCachedFileInfo(const cRZString &key, sCacheEntry_008FD998 *out);   // slot 18  0x008FD227
	virtual void V19_008FD998();
	virtual void GetCachedDataSize_008FD998();
	virtual void GetTimeCreated_008FD998();
	virtual void GetTimeNow_008FD998();                                           // slot 22
	virtual bool AddNewCachedData(const cRZString &key, const void *data, unsigned long size, bool copyData, bool flag, long ttl);             // slot 23  0x008FD998
	virtual bool AddNewCachedData_008FD998(const cRZString &key, const cRZString &path, bool copyIntoCache, bool flag, long ttl);   // slot 24
	virtual bool RemoveCachedData_008FD998(const cRZString &key);                             // slot 25  0x008FD69C
	virtual bool GetNewCacheFileName_008FD998(const cRZString &key, cRZString &outName);    // slot 26  0x008FCD49

	bool RemoveCachedFile_008FD998(const sCacheEntry_008FD998 &e);   // 0x008FC669
	void PurgeExpired_008FD998();                     // 0x008FD258
	int FileSize_008FD998(const cRZString *name);     // 0x008FC887

	char pad04;           // +4 (initialized flag)
	unsigned refs;        // +8
	cRZString dir;        // +0xC
	cRZString name;       // +0x20
	tCacheMap_008FD998 map;        // +0x34
	int defA, defB, defTtl;   // +0x48, +0x4c, +0x50
	unsigned c54, c58;
};

#pragma code_seg(".text$008FD998")
bool NetworkFileCache_008FD998::AddNewCachedData(const cRZString &key, const void *data, unsigned long size, bool copyData, bool flag, long ttl)
{
	bool ok = false;
	if (key.size() == 0)
		return false;
	c54++;
	if (++c58 > 0x28)
		PurgeExpired_008FD998();
	tCacheMap_008FD998::iterator it = map.find(key);
	if (it != map.end())
	{
		sCacheEntry_008FD998 &old = it->second;
		if (old.buf)
			old.buf->Release();
		RemoveCachedFile_008FD998(old);
		map.erase(it);
	}
	if (data && size)
	{
		sCacheEntry_008FD998 entry;
		sCacheBuf *buf = new sCacheBuf((char *)data, size);
		buf->refs++;
		entry.buf = buf;
		entry.a18 = size;
		entry.a1c = flag;
		long life = ttl == -1 ? defTtl : ttl;
		entry.a20 = life;
		long now = time(0);
		entry.a24 = now;
		entry.a28 = now;
		entry.a2c = life < 0 ? 0x7fffffff : now + life;
		if (copyData)
		{
			char *copy = new char[size];
			memcpy(copy, data, size);
			buf->data = copy;
		}
		map.insert(tCacheMap_008FD998::value_type(key, entry));
		ok = true;
	}
	return ok;
}
#pragma code_seg()
