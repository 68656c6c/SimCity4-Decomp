#ifndef SC4_CPIESHAPE_H
#define SC4_CPIESHAPE_H

#include "gzcom.h"

class cIGZPieCanvas;
class cIGZWinPie;

class cPieShape
{
public:
	virtual ~cPieShape() {}   // 0x009B4023
	virtual void DrawSelf(cIGZWinPie *target, cIGZPieCanvas *c) {}   // 0x0096E960
	uint32_t m4;
};

#endif
