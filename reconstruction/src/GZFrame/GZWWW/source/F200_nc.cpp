// flags: o1
// More methods of the browser disk cache (see src/o1/NetCache.cpp; names inferred).
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include "gzcom.h"
#include "cRZFile.h"
#include "NetworkFileCache.h"

extern "C" long __cdecl time(long *t);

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

#include <hash_map>
typedef std::hash_map<cRZString, sCacheEntry, sCacheHash, sCacheEq> tCacheMap;

#pragma code_seg(".text$008FCEEB")
bool NetworkFileCache::GetNewCacheFilePath(cRZString *url, cRZString *out, const cRZString *dirp)
{
	int t = time(0);
	cRZFile f;
	cRZString ext;
	cRZString nm;
	if (!dirp)
		dirp = &dir;
	unsigned len = url->size();
	unsigned pos = url->rfind('.');
	if (pos < len)
	{
		if (len - pos <= 8 && len - pos >= 2)
			ext.assign(*static_cast<std::string *>(url), pos, len - pos);
	}
	for (unsigned i = 0; i < ext.size(); )
	{
		char c = ext[i];
		if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '.')
			i++;
		else
			ext.erase(i, 1);
	}
	ext.append(G_B1614C);
	for (int k = 0; k < 10000; t--, k++)
	{
		nm.Sprintf("%d%s", t, ext.c_str());
		*out = *dirp;
		out->append(nm);
		f.SetPath(*out);
		if (f.Open(2, 0, 1))
		{
			f.Close();
			return true;
		}
	}
	return false;
}

#pragma code_seg()
