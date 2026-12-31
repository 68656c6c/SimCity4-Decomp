#ifndef SC4_SCACHEEQ_H
#define SC4_SCACHEEQ_H

class cRZString;

struct sCacheEq
{
	bool operator()(const cRZString &a, const cRZString &b) const;   // 0x0063C020
};

#endif
