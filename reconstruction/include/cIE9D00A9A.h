#ifndef SC4_CIE9D00A9A_H
#define SC4_CIE9D00A9A_H

#include "gzcom.h"

// +0x1C interface
class cIE9D00A9A : public cIGZUnknown
{
public:
	virtual bool SetObject(cIGZUnknown *object) = 0;
	virtual bool ClearObject() = 0;
	virtual uint32_t Unknown05() = 0;
};

#endif
