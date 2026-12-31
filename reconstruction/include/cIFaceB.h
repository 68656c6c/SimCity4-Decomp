#ifndef SC4_CIFACEB_H
#define SC4_CIFACEB_H

#include "gzcom.h"

class cIFaceB
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual bool Slot3(uint32_t, uint32_t) = 0;   // 0x0093877E
};

#endif
