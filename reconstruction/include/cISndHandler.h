#ifndef SC4_CISNDHANDLER_H
#define SC4_CISNDHANDLER_H

#include "gzcom.h"

// a handler that is offered every submitted sound
class cISndHandler : public cIGZUnknown
{
public:
	virtual bool Offer(cIGZUnknown *sound) = 0;    // +0x0C
};

#endif
