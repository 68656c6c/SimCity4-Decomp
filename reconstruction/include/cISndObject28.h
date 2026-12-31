#ifndef SC4_CISNDOBJECT28_H
#define SC4_CISNDOBJECT28_H

#include "gzcom.h"

class cISndObject28 : public cIGZUnknown
{
public:
	virtual uint32_t Get() = 0;                     // +0x0C
	virtual uint32_t Get10() = 0;                   // +0x10
};

#endif
