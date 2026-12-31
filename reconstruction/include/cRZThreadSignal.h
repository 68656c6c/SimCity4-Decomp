#ifndef SC4_CRZTHREADSIGNAL_H
#define SC4_CRZTHREADSIGNAL_H

#include "cIGZThreadSignal.h"

class cRZThreadSignal : public cIGZThreadSignal
{
public:
	cRZThreadSignal(bool manualReset);   // 0x00932E65
	virtual ~cRZThreadSignal();          // 0x00932EC8

	virtual uint32_t Release();
	virtual bool Signal();
	virtual bool Broadcast();
	virtual uint32_t TimedWait(uint32_t waitTimeInMicroseconds);
	virtual bool IsValid();

protected:
	void *signal;
};

#endif
