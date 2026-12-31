#ifndef SC4_SCHEAT_H
#define SC4_SCHEAT_H

#include "cRZString.h"

struct sCheat
{
	cRZString name;
	uint32_t id;
	bool state;
	sCheat() {}
	sCheat(const sCheat &o);   // 0x009217F2
};

#endif
