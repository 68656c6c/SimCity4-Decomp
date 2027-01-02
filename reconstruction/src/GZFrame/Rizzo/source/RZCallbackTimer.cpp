// flags: o1
// cRZCallbackTimer (inferred name; vtable 0x00AD1F14): a timer that asks a
// scheduler service (service 0xA76C78E7, interface 0x276C784B) to call a
// function periodically or once. All live timers are kept in a global set
// guarded by a critical section; the scheduler's callback looks its timer up
// there before using it.
#include <set>
#include "gzcom.h"
#include "cRZCriticalSection.h"
#include "cIGZFramework.h"
#include "cIGZScheduler.h"
#include "cRZCallbackTimer.h"

typedef void (__cdecl *TimerFunc)(void *arg);

class cIGZTimerScheduler : public cIGZUnknown
{
public:
	virtual cIGZTimerScheduler *GetScheduler() = 0;                                              // +0x0C (on the service)
	virtual void Cancel(uint32_t handle) = 0;                                                    // +0x10
};

class cIGZSchedulerService : public cIGZUnknown
{
public:
	virtual cIGZScheduler *GetScheduler() = 0;
};

cIGZFramework *RZGetFramework();  // 0x008793EC

extern cRZCriticalSection gTimerLock;       // 0x00B62AA8
extern std::set<unsigned int> gTimers;      // 0x00B62A9C
extern char gDefaultScheduler[];            // 0x00B62AB0 (a static do-nothing scheduler object)

#pragma code_seg(".text$00932C23")
cRZCallbackTimer::cRZCallbackTimer()
{
	enabled = true;
	func = 0;
	resolution = 100;
	period = 1000;
	running = false;
	oneShot = false;
	handle = 0;
	scheduler = 0;
	userObj = 0;
	gTimerLock.Lock();
	unsigned int key = (unsigned int)this;
	gTimers.insert(key);
	gTimerLock.Unlock();
	scheduler = (cIGZScheduler *)gDefaultScheduler;
	enabled = false;
	SetEnabled(true);
}

#pragma code_seg(".text$00932AFE")
cRZCallbackTimer::~cRZCallbackTimer()
{
	gTimerLock.Lock();
	unsigned int key = (unsigned int)this;
	std::set<unsigned int>::iterator it = gTimers.find(key);
	if (it != gTimers.end())
		gTimers.erase(it);
	gTimerLock.Unlock();
	if (running)
		Stop();
	if (userObj)
	{
		userObj->Release();
		userObj = 0;
	}
	func = 0;
	arg = 0;
	if (scheduler)
	{
		if (enabled)
			scheduler->Release();
		scheduler = 0;
	}
}

#pragma code_seg(".text$0093294A")
bool cRZCallbackTimer::SetResolution(uint32_t newResolution)
{
	cIGZUnknown *obj = userObj;
	if (obj)
		obj->AddRef();
	resolution = newResolution;
	if (running)
	{
		Stop();
		if (oneShot)
			StartOneShot(0, 0);
		else
			StartPeriodic(0, 0);
	}
	if (obj)
	{
		if (userObj)
			obj->Release();
		userObj = obj;
	}
	return true;
}

#pragma code_seg(".text$009329A0")
bool cRZCallbackTimer::GetResolution(uint32_t *out)
{
	*out = resolution;
	return true;
}

#pragma code_seg(".text$009329AE")
bool cRZCallbackTimer::SetPeriod(uint32_t newPeriod)
{
	cIGZUnknown *obj = userObj;
	if (obj)
		obj->AddRef();
	period = newPeriod;
	if (running)
	{
		Stop();
		if (oneShot)
			StartOneShot(0, 0);
		else
			StartPeriodic(0, 0);
	}
	if (obj)
	{
		if (userObj)
			obj->Release();
		userObj = obj;
	}
	return true;
}

#pragma code_seg(".text$00932A04")
bool cRZCallbackTimer::GetPeriod(uint32_t *out)
{
	*out = period;
	return true;
}

#pragma code_seg(".text$00932CB8")
bool cRZCallbackTimer::StartPeriodic(uint32_t newPeriod, cIGZUnknown *obj)
{
	if (!running && func)
	{
		if (obj)
		{
			obj->AddRef();
			userObj = obj;
		}
		if (newPeriod)
			period = newPeriod;
		running = true;
		handle = scheduler->Schedule((TimerFunc)OnTimer, this, period, 0, 0);
		if (!handle)
		{
			running = false;
			if (obj)
				obj->Release();
			userObj = 0;
			return false;
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$00932D21")
bool cRZCallbackTimer::StartOneShot(uint32_t delay, cIGZUnknown *obj)
{
	if (!running && func)
	{
		if (!delay)
			delay = period;
		if (obj)
		{
			obj->AddRef();
			userObj = obj;
		}
		running = true;
		oneShot = true;
		handle = scheduler->Schedule((TimerFunc)OnTimer, this, delay, 1, 0);
		if (!handle)
		{
			running = false;
			oneShot = false;
			if (obj)
				obj->Release();
			userObj = 0;
			return false;
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$00932A12")
bool cRZCallbackTimer::Stop()
{
	if (handle)
	{
		scheduler->Cancel(handle);
		if (userObj)
		{
			userObj->Release();
			userObj = 0;
		}
		handle = 0;
		oneShot = false;
		running = false;
	}
	return true;
}

#pragma code_seg(".text$00932B83")
bool cRZCallbackTimer::IsRunning()
{
	return running;
}

#pragma code_seg(".text$00932A4A")
bool cRZCallbackTimer::SetCallbackFunction(TimerFunc f, void *a)
{
	func = f;
	arg = a;
	return true;
}

#pragma code_seg(".text$00932A5D")
bool cRZCallbackTimer::SetEnabled(bool enable)
{
	if (enabled != enable)
	{
		enabled = enable;
		if (enable)
		{
			cIGZFramework *fw = RZGetFramework();
			cIGZSchedulerService *svc = 0;
			if (fw && fw->GetSystemService(0xA76C78E7, 0x276C784B, (void **)&svc))
			{
				cIGZScheduler *s = svc->GetScheduler();
				if (scheduler != s)
				{
					if (scheduler)
						scheduler->Release();
					scheduler = s;
					if (s)
						s->AddRef();
				}
				svc->Release();
			}
			else
			{
				enabled = false;
				if (scheduler != (cIGZScheduler *)gDefaultScheduler)
				{
					if (scheduler)
						scheduler->Release();
					scheduler = (cIGZScheduler *)gDefaultScheduler;
				}
				return false;
			}
		}
		else
			scheduler = (cIGZScheduler *)gDefaultScheduler;
	}
	return true;
}

#pragma code_seg(".text$00932B87")
void __cdecl cRZCallbackTimer::OnTimer(cRZCallbackTimer *timer)
{
	gTimerLock.Lock();
	unsigned int key = (unsigned int)timer;
	if (gTimers.find(key) == gTimers.end())
		gTimerLock.Unlock();
	else
	{
		TimerFunc f = timer->func;
		cIGZUnknown *obj = timer->userObj;
		void *a = timer->arg;
		bool once = timer->oneShot;
		if (obj)
			obj->AddRef();
		if (once)
		{
			if (timer->userObj)
			{
				timer->userObj->Release();
				timer->userObj = 0;
			}
			timer->handle = 0;
			timer->running = false;
			timer->oneShot = false;
		}
		gTimerLock.Unlock();
		if (f)
		{
			f(a);
			if (obj)
				obj->Release();
		}
	}
}
#pragma code_seg()
