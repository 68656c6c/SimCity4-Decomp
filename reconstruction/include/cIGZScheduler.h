#ifndef SC4_CIGZSCHEDULER_H
#define SC4_CIGZSCHEDULER_H

#include "gzcom.h"

typedef void (__cdecl *TimerFunc)(void *arg);
typedef void (__cdecl *TimerFunc)(void *arg);

class __declspec(novtable) cIGZScheduler
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual uint32_t Schedule(TimerFunc func, void *arg, uint32_t interval, bool oneShot, bool fixedRate) = 0;
	virtual bool Cancel(uint32_t id) = 0;
	virtual uint32_t SetPriority(int32_t priority) = 0;   // of its thread (0x00933653)
	virtual uint32_t GetPriority() = 0;   // of its thread (0x0093365B)
	virtual uint32_t GetThreadId() = 0;
};

#endif
