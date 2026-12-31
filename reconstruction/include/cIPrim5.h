#ifndef SC4_CIPRIM5_H
#define SC4_CIPRIM5_H

#include "gzcom.h"

class __declspec(novtable) cIPrim5
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual bool Slot3(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) = 0;
	virtual ~cIPrim5() {}
};

#endif
