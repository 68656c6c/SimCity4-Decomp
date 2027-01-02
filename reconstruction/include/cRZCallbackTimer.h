#ifndef SC4_CRZCALLBACKTIMER_H
#define SC4_CRZCALLBACKTIMER_H

#include "gzcom.h"

class cIGZScheduler;

typedef void (__cdecl *TimerFunc)(void *arg);

class cRZCallbackTimer
{
public:
	bool Start(uint32_t interval, cIGZUnknown *owner);        // 0x00932CB8
	void Init();
	cRZCallbackTimer();
	virtual ~cRZCallbackTimer();

	virtual bool SetResolution(uint32_t resolution);
	virtual bool GetResolution(uint32_t *out);
	virtual bool SetPeriod(uint32_t period);
	virtual bool GetPeriod(uint32_t *out);
	virtual bool StartPeriodic(uint32_t period, cIGZUnknown *userObj);
	virtual bool StartOneShot(uint32_t delay, cIGZUnknown *userObj);
	virtual bool Stop();
	virtual bool IsRunning();
	virtual bool SetCallbackFunction(TimerFunc func, void *arg);
	virtual bool SetCallback2(TimerFunc func, void *arg);
	virtual bool SetEnabled(bool enable);
	virtual cIGZScheduler *GetScheduler();   // 0x009D8564

	static void __cdecl OnTimer(cRZCallbackTimer *timer);

private:
	bool enabled;              // +0x04
	TimerFunc func;            // +0x08
	void *arg;                 // +0x0C
	uint32_t resolution;       // +0x10
	uint32_t period;           // +0x14
	bool running;              // +0x18
	bool oneShot;              // +0x19
	uint32_t handle;           // +0x1C
	cIGZScheduler *scheduler;  // +0x20
	cIGZUnknown *userObj;      // +0x24
};

#endif
