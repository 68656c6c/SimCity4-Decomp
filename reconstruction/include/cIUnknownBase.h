#ifndef SC4_CIUNKNOWNBASE_H
#define SC4_CIUNKNOWNBASE_H

#include "gzcom.h"

class cIUnknownBase
{
public:
	virtual bool QueryInterface(uint32_t riid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
