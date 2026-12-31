#ifndef SC4_CIBDDA72DDTARGET_H
#define SC4_CIBDDA72DDTARGET_H

#include "gzcom.h"

class cIBDDA72DDTarget : public cIGZUnknown
{
public:
	virtual void OnTick(uint32_t) = 0;
};

#endif
