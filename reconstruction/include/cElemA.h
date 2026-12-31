#ifndef SC4_CELEMA_H
#define SC4_CELEMA_H
// cElemA, from src/o1/std/GZWinPieData_l.cpp.
// The name is ours. The original is probably LineGraphSeriesInfo (constructor 0x0076BD20, work/gx/winmac.tsv, by likeness only).
#include "gzcom.h"
#include "cRZString.h"

struct cElemA
{
	uint8_t b0, b1;
	int32_t i4;
	uint8_t b8;
	int32_t iC;
	int32_t i10;
	cRZString s;   // +0x14
	cElemA();   // 0x0076BD20
	cElemA &operator=(const cElemA &o);   // 0x009B974E
};

#endif
