#ifndef SC4_CISNDHANDLER_H
#define SC4_CISNDHANDLER_H

#include "gzcom.h"

class cISnd5B523BA4;

// a handler that is offered every sound event. Its original name is cIGZSndEventHandler (vtable 0x00A931C4, slot 3 DoEvent(cIGZSndEventStd *))
class cISndHandler : public cIGZUnknown
{
public:
	virtual bool DoEvent(cISnd5B523BA4 *event) = 0;    // +0x0C
};

#endif
