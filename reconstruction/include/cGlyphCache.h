#ifndef SC4_CGLYPHCACHE_H
#define SC4_CGLYPHCACHE_H
// cGlyphCache, from src/o1/cGZFont/GlyphCache.cpp.
// The name is ours. The original is cGZFont::CachedBitmapData, Reset is Clear (0x008982BA, names/mac64_pairs.tsv).
#include "gzcom.h"

struct cGlyphHash
{
	char data[0x14];
	void clear();     // 0x0097C1A2
	~cGlyphHash();    // 0x0099784E
};

struct cGlyphCache
{
	char *buffer;          // +0x00
	uint32_t f4, f8, fc, f10, f14;
	cGlyphHash table;      // +0x18
	__declspec(noinline) void Reset();   // 0x008982BA
	~cGlyphCache();                     // 0x0089892E
};

#endif
