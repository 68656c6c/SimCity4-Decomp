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

struct tAllocTmp { tAllocTmp() {} };
struct tStrNode
{
	tStrNode *next;
	tStrNode *prev;
	cRZString str;
};
struct tFileList
{
	tFileList(const tAllocTmp &a = tAllocTmp());   // 0x0043AEF0
	~tFileList();                                   // 0x0043AF20
	tStrNode *header;
};
struct tWatcher
{
	tWatcher(const cRZString *dir, uint32_t a, uint32_t b, uint32_t c);   // 0x0091BD31
	~tWatcher();                                                         // 0x0091B2F7
	void SetPattern(const cRZString *pat, uint32_t a);                   // 0x0091BCD7
	bool ReadEntries(tFileList *out);                                    // 0x0091B9C7
	char d[0x34];
};
#include <hash_map>
typedef std::hash_map<cRZString, sCacheEntry, sCacheHash, sCacheEq> tCacheMap;

#pragma code_seg(".text$008FC6E0")
bool NetworkFileCache::RemoveUnusedCachedFiles()
{
	tWatcher w(&dir, 0, 0, 0);
	tFileList files;
	cRZString pattern(G_B16150);
	w.SetPattern(&pattern, 0);
	if (w.ReadEntries(&files))
	{
		tStrNode *end = files.header;
		for (tStrNode *node = end->next; node != end; node = node->next)
		{
			cRZString *s = &node->str;
			tCacheMap::iterator it = map.begin();
			while (it != map.end())
			{
				if (*static_cast<std::string *>(&it->second.name) == *static_cast<std::string *>(s))
					break;
				++it;
			}
			if (it == map.end())
				RemoveCachedFile(*(sCacheEntry *)s);
		}
	}
	return true;
}
#pragma code_seg()
