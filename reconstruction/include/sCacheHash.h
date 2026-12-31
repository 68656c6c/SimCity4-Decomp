#ifndef SC4_SCACHEHASH_H
#define SC4_SCACHEHASH_H

class cRZString;

struct sCacheHash
{
	unsigned operator()(const cRZString &s) const;   // 0x008FC450
};

#endif
