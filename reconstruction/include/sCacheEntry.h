#ifndef SC4_SCACHEENTRY_H
#define SC4_SCACHEENTRY_H

#include "cRZString.h"

struct sCacheBuf;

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

#endif
