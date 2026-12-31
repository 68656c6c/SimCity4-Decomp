#ifndef SC4_CELEMB_H
#define SC4_CELEMB_H

#include "cRZString.h"

struct cElemB
{
	uint8_t b0;
	int32_t i4;
	uint8_t b8;
	int32_t iC;
	int32_t i10;
	cRZString s;   // +0x14
	cElemB();   // 0x009B74CE
	cElemB &operator=(const cElemB &o);   // 0x009B9F6B
};

#endif
