#ifndef SC4_CIGZTHREADSIGNAL_H
#define SC4_CIGZTHREADSIGNAL_H

#include "gzcom.h"

class cIGZThreadSignal
{
public:
	virtual uint32_t Release() = 0;
	virtual bool Signal() = 0;
	virtual bool Broadcast() = 0;
	virtual uint32_t TimedWait(uint32_t waitTimeInMicroseconds) = 0;
	virtual bool IsValid() = 0;
};

#endif
