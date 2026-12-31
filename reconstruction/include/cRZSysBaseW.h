#ifndef SC4_CRZSYSBASEW_H
#define SC4_CRZSYSBASEW_H
// The name is ours; the original is cRZSystemService (0x0091DD67), whose slots cRZSystemService.h has.

#include "gzcom.h"

// (the system-service base of the window manager at +4: a class with its own QueryInterface, the service slots 10 and 11 initialise and shut down, 12 ticks)
class cRZSysBaseW
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x0091DD67
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool OnTick(uint32_t tick);
};

#endif
