#ifndef SC4_CITICKTARGET_H
#define SC4_CITICKTARGET_H

#include "gzcom.h"

class cITickTarget
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void T3(uint32_t unused) = 0;
};

#endif
