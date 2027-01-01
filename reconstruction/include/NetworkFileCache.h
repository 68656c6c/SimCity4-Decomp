#ifndef SC4_NETWORKFILECACHE_H
#define SC4_NETWORKFILECACHE_H

#include <hash_map>
#include "cRZString.h"
#include "sCacheEntry.h"
#include "sCacheEq.h"
#include "sCacheHash.h"

struct cBrowserStr;
struct sCacheBuf;

typedef std::hash_map<cRZString, sCacheEntry, sCacheHash, sCacheEq> tCacheMap;

// the browser's disk cache ("Maxis Network Cache\"; vtable 0x00ACD418, names inferred except the methods that the Mac editions name)
// Its name in the 64-bit Mac edition (names/mac64_pairs.tsv): NetworkFileCache.
class NetworkFileCache
{
public:
	virtual ~NetworkFileCache();                               // slot 0
	virtual bool Init();                                // slot 1   0x008FDDE8
	virtual bool Shutdown();                            // slot 2   0x008FD3D9
	virtual void V3();
	virtual unsigned Release();                         // slot 4   0x008FC3EF
	virtual bool GetCacheDirectory(cRZString &out);     // slot 5   0x008FCC18
	virtual bool SetCacheDirectory(const cRZString &dir);   // slot 6   0x008FCC2A
	virtual bool GetCacheIniFileName(cRZString &out);   // slot 7   0x008FCC87
	virtual bool SetCacheIniFileName(const cRZString &name);   // slot 8   0x008FCC99
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual bool IsCachedDataPresent(const cRZString &key);   // slot 12  0x008FD0DC
	virtual bool IsCachedDataPresentAsRAMData(const cRZString &key);   // slot 13  0x008FD145
	virtual bool IsCachedDataPresentAsFileData(const cRZString &key);   // slot 14  0x008FD1B4
	virtual void V15();
	virtual bool GetCachedDataAsFile(int key, cBrowserStr *out);
	virtual bool GetCachedFileInfo(const cRZString &key, sCacheEntry *out);   // slot 18  0x008FD227
	virtual bool GetCachedFileInfo(const cRZString &key, sCacheEntry **out);   // slot 17  0x008FC5B3
	virtual bool ForceCachedDataIntoFile(int key);
	virtual int GetCachedDataSize(const cRZString *key);
	virtual int GetTimeCreated(const cRZString *key);
	virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
	virtual bool V26(int key, sCacheEntry *e);

	bool RemoveCachedFile(const sCacheEntry &e);   // 0x008FC669
	bool UpdateCacheIniFile();    // 0x008FC9B1
	void ClearAll();      // 0x008FD2CC

	char pad04;           // +4 (initialized flag)
	unsigned refs;        // +8
	cRZString dir;        // +0xC
	cRZString name;       // +0x20
	tCacheMap map;        // +0x34
	int defA, defB, defTtl;   // +0x48, +0x4c, +0x50
	unsigned c54, c58;
	bool GetCachedDataAsData(int key, sCacheBuf **out);   // 0x008FD3F6 (slot 15)
	bool RemoveCachedData(const cRZString &key);        // 0x008FD69C
	NetworkFileCache();                            // 0x008FD389
	bool RemoveUnusedCachedFiles();                         // 0x008FC6E0
	bool ReadCacheIniFile();                       // 0x008FDD39
	bool GetNewCacheFileName(cRZString *url, cRZString *outName);   // 0x008FCD49
	bool GetNewCacheFilePath(cRZString *url, cRZString *out, const cRZString *dirp);   // 0x008FCEEB
	bool AddNewCachedData(const cRZString *key, void *data, unsigned size, bool copy, bool flag, int ttl);   // 0x008FD998
	void PurgeExpired();                    // 0x008FD258
	bool WriteDataToFile(const cRZString *name, const void *data, unsigned n);   // 0x008FC7D7
	int FileSize(const cRZString *name);    // 0x008FC887

};

#endif
