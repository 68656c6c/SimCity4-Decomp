#ifndef SC4_CIFACE1_H
#define SC4_CIFACE1_H
// cIFace1, from src/o1/cClass2B2E/Class2B2EB869.cpp
// The names are ours (no original name is known).

#include "gzcom.h"

struct cIFace1
{
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual bool Slot3(uint32_t, uint32_t, uint32_t, uint32_t) = 0;
};

#endif
