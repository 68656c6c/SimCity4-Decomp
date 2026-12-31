#ifndef SC4_CIFXAD_H
#define SC4_CIFXAD_H

#include "gzcom.h"

struct cIFxAd
{
	virtual void Slot0() = 0;
	virtual void Slot1() = 0;
	virtual uint32_t Release() = 0;
	virtual void Flush() = 0;
	virtual void P4() = 0; virtual void P5() = 0; virtual void P6() = 0; virtual void P7() = 0;
	virtual void P8() = 0; virtual void P9() = 0; virtual void P10() = 0; virtual void P11() = 0;
	virtual void P12() = 0; virtual void P13() = 0;
	virtual void WriteC(const char *s) = 0;
};

#endif
