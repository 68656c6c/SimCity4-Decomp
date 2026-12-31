// flags: o1
// cGZThreadService (inferred name; clsid 0xE953DA68, interface 0xE953DA64,
// vtable 0x00ADA628, 0x30 bytes): a named background-thread service. The
// thread bookkeeping (running flag, stop request, wake-up event, the thread
// object and a lock) lives in a separate 0x20-byte state block (inferred name
// cThreadServiceState) at +0x2C. Slot meanings are partly unknown.
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZCriticalSection.h"
#include "cRZTimer.h"
#include "cRZAutoRefCount.h"
#include "cGZThreadService.h"
#include "cRZThreadObj.h"
#include "cThreadServiceState.h"
#include "cRZThread.h"

extern "C" __declspec(dllimport) int __stdcall SetEvent(void *event);

#pragma code_seg(".text$00984F9A")
uint32_t GetClassID984F9A()
{
	return 0xE953DA68;
}

#pragma code_seg(".text$00984FA0")
cThreadServiceState::cThreadServiceState()
{
	running = false;
	changeHandle = 0;
	wakeEvent = 0;
	stopRequested = false;
}

#pragma code_seg(".text$00984FC4")
cThreadServiceState::~cThreadServiceState()
{
}

#pragma code_seg(".text$00984FD8")
bool cGZThreadService::QueryInterface(uint32_t iid, void **outPtr)
{
	if (outPtr == NULL)
		return false;
	if (iid == 1 || iid == 0xE953DA64)
	{
		*outPtr = this;
		AddRef();
		return true;
	}
	else
		return false;
}

#pragma code_seg(".text$00985001")
uint32_t cGZThreadService::Release()
{
	if (--refCount == 0)
	{
		delete this;
		return 0;
	}
	return refCount;
}

#pragma code_seg(".text$00985013")
bool cGZThreadService::GetName(cIGZString &out)
{
	out.Copy(name);
	return false;
}

#pragma code_seg(".text$00985027")
void cGZThreadService::SetField28(uint32_t value)
{
	field28 = value;
}

#pragma code_seg(".text$00985075")
bool cGZThreadService::IsRunning()
{
	return state->running;
}

#pragma code_seg(".text$00985148")
cGZThreadService::cGZThreadService() :
	refCount(0),
	field1C(0),
	field20(0),
	field28(0),
	state(0)
{
	state = new cThreadServiceState;
}

#pragma code_seg(".text$0098518D")
cGZThreadService::~cGZThreadService()
{
	Shutdown();
	delete state;
}

#pragma code_seg(".text$0098510A")
bool cGZThreadService::Shutdown()
{
	state->lock.Lock();
	if (state->running)
		Stop();
	state->lock.Unlock();
	owner = 0;
	return true;
}

#pragma code_seg(".text$00985031")
void cGZThreadService::Configure(cIGZString const &newName, uint32_t first, uint32_t second)
{
	state->lock.Lock();
	if (state->running)
	{
		state->lock.Unlock();
		return;
	}
	static_cast<cIGZString &>(name).Copy(newName);
	field1C = first;
	field20 = second;
	state->lock.Unlock();
}

#pragma code_seg(".text$0098507B")
bool cGZThreadService::Stop()
{
	bool stopped = false;
	state->lock.Lock();
	if (state->running)
	{
		void *wakeEvent = state->wakeEvent;
		state->stopRequested = true;
		state->lock.Unlock();
		if (wakeEvent)
			SetEvent(wakeEvent);
		cRZTimer timer(4);
		timer.Start();
		while (state->running)
		{
			if (timer.GetElapsedTime() >= 3000)
				break;
			cRZThread::SleepCurrentThread(100000);
		}
		stopped = true;
	}
	else
		state->lock.Unlock();
	return stopped;
}

#pragma code_seg(".text$0098540F")
bool cGZThreadService::Start()
{
	bool started = false;
	state->lock.Lock();
	if (!state->running && field1C != 0 && !name.empty())
	{
		state->stopRequested = false;
		state->running = true;
		if (state->thread.Create(ThreadMain, this))
			started = true;
		else
			state->running = false;
	}
	state->lock.Unlock();
	return started;
}

#pragma code_seg()
