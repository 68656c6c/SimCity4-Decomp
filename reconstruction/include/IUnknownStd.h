#ifndef SC4_IUNKNOWNSTD_H
#define SC4_IUNKNOWNSTD_H

#include "gzcom.h"

// a COM interface in the stdcall style (the object is the first stack argument)
struct IUnknownStd
{
	virtual long __stdcall QueryInterface(const void *iid, void **out) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
};

#endif
