#ifndef SC4_CIAA11A64F_H
#define SC4_CIAA11A64F_H

#include "gzcom.h"

// +0x10 interface
class cIAA11A64F : public cIGZUnknown
{
public:
	virtual bool Notify() = 0;
};

#endif
