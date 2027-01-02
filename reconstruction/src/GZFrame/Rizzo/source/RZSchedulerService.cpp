// flags: o1
// The scheduler service (inferred name cRZSchedulerService; service id
// 0xA76C78E7, interface 0x276C784B): a system service that owns one
// cRZScheduler (dec/w7_scheduler.cpp). Layout: +0 service interface (vtable
// 0x00AD1DA0), +4 cRZSystemService (vtable 0x00AD1D6C), +8 its cRZUnknown
// (vtable 0x00AD1D54), scheduler at +0x20.
#include "cRZUnknown.h"
#include "cIGZSystemService.h"
#include "cIGZScheduler.h"
#include "cRZSystemService.h"

typedef void (__cdecl *TimerFunc)(void *arg);

class cIGZRunnable
{
public:
	virtual uint32_t Run(void *param) = 0;
};

// (see dec/w7_scheduler.cpp for the real class)
class cRZScheduler : public cIGZScheduler, public cIGZRunnable
{
public:
	cRZScheduler();
	virtual ~cRZScheduler();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t Schedule(TimerFunc func, void *arg, uint32_t interval, bool oneShot, bool fixedRate);
	virtual bool Cancel(uint32_t id);
	virtual uint32_t SetPriority(int32_t priority);
	virtual uint32_t GetPriority();
	virtual uint32_t GetThreadId();
	virtual uint32_t Run(void *param);

	bool IsRefCounted();                // 0x009334E3
	void SetRefCounted(bool enable);    // 0x009334E7
private:
	char data[0x50 - 8];
};

class cIGZSchedulerService : public cIGZUnknown
{
public:
	virtual cIGZScheduler *GetScheduler() = 0;
};

class cRZSchedulerService : public cIGZSchedulerService, public cRZSystemService
{
public:
	cRZSchedulerService();
	virtual ~cRZSchedulerService();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZScheduler *GetScheduler();

private:
	cRZScheduler *scheduler;   // +0x20
};

#pragma code_seg(".text$009304A6")
cRZSchedulerService::cRZSchedulerService()
	: cRZSystemService(0xA76C78E7, 0x2DC6BF), scheduler(0)
{
	scheduler = new cRZScheduler;
	scheduler->SetRefCounted(true);
	scheduler->AddRef();
}

#pragma code_seg(".text$009303EE")
cRZSchedulerService::~cRZSchedulerService()
{
	if (scheduler->IsRefCounted())
		scheduler->Release();
	else if (scheduler)
		delete scheduler;
	scheduler = 0;
}

#pragma code_seg(".text$00930436")
bool cRZSchedulerService::QueryInterface(uint32_t iid, void **outPtr)
{
	switch (iid)
	{
	case 1:
	case 0x276C784B:
		*outPtr = (cIGZSchedulerService *)this;
		AddRef();
		return true;
	case 0x287FB697:
		*outPtr = (cRZSystemService *)this;
		AddRef();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D8564")
cIGZScheduler *cRZSchedulerService::GetScheduler()
{
	return scheduler;
}
#pragma code_seg()
