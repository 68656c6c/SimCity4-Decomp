#ifndef SC4_CIPRIMA_H
#define SC4_CIPRIMA_H

#include "gzcom.h"

class __declspec(novtable) cIPrimA
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual bool Slot3(uint32_t a, const char **attrs, uint32_t n, uint32_t d) = 0;   // 0x00943809: the start of an element
	virtual void Slot4() = 0;
	virtual bool Slot5(const char *s, uint32_t unused) = 0;   // 0x00940868
	virtual void Slot6() = 0;
	virtual void Slot7() = 0;
	virtual void Slot8() = 0;
	virtual void Slot9() = 0;
	virtual void Slot10() = 0;
	virtual bool Slot11(uint32_t, uint32_t, uint32_t, uint32_t) = 0;
};

#endif
