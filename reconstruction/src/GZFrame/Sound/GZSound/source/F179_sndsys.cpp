// flags: o1
// cGZSndSys (class name from the Mac build; class ID 0xE41CE9FD, created by director
// 0xE9D3A40B, constructor 0x00968773, 0x128 bytes): the sound service 0x106077D2.
// It is a dispatcher: it holds lists of child objects (the sound backends) and
// forwards listener, environment and per-sound settings to them while keeping
// copies of the values itself. Six interfaces: the service 0x106077D2 (primary,
// vtable 0x00AD7180), cIGZSystemService (+4, 0x00AD714C), cIGZMessageTarget2
// (+8, 0x00AD713C), the listener 0x406077D2 (+0xC, 0x00AD7110), the
// environment 0x5B30E7B3 (+0x10, 0x00AD70DC) and 0xAB79E31C (+0x14,
// 0x00AD70C8). The other names are inferred.
#include <windows.h>
#include <string.h>
#include <string>
#include <list>
#include <map>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cRZCriticalSection.h"
#include "cRZTimer.h"
#include "models/RZSysServPtr.h"
#include "cIGZMessage2.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSystemService.h"
#include "cISndChild.h"
#include "cISndEnvironment.h"
#include "cISndHandler.h"
#include "cISndListener.h"
#include "cISndMaster.h"
#include "cISndMixer.h"
#include "cISndService.h"
#include "cGZSndSys.h"

struct sQueueF179
{
	uint8_t body[0x1c];
	sQueueF179();   // 0x0092DD7E
};

class cISvcMsgSrv : public cIGZUnknown
{
public:
	virtual void Unused03(); virtual void Unused04();
	virtual bool AddNotification(cIGZMessageTarget2 *target, uint32_t type);   // +0x14
	virtual bool RemoveNotification(cIGZMessageTarget2 *target, uint32_t type);   // +0x18
};
cISvcMsgSrv *GetMsgSrvF179();   // 0x00913BC3

class cICOMXF179
{
public:
	virtual void u0(); virtual void u1(); virtual void u2();
	virtual bool GetClassObject(uint32_t clsid, uint32_t iid, void **out);   // +0x0C
};
cICOMXF179 *GZCOMXF179();   // 0x0090DDF1

void SndTickUpdate(void *sys);   // 0x009666F4

#pragma code_seg(".text$00967FE4")
bool cGZSndSys::Init()
{
	cRZCriticalSectionHolder guard(lock60);
	if (!hasName)
	{
		cRZSysServPtrGame<cIServiceE0203660, 0xE0203660, 0x2073215D> service;
		if (service)
		{
			cRZString text(service->GetName());
			SetDataDirectory(text);
		}
	}
	GetMsgSrvF179()->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xDB53383B);
	if (GetEnabledFlag() && !GetFlag3D())
	{
		master.Assign((cISndMaster *)new sQueueF179);
		GZCOMXF179()->GetClassObject(0x9D4C6B95, 0x5D4C6B90, objectD8.AsPPVoid());
		GZCOMXF179()->GetClassObject(0xBDF613B4, 0x3DF613A1, objectDC.AsPPVoid());
		unk58 = new cRZTimer(4);
		unk58->Start();
		timer.Start();
		fader = new cRZCallbackTimer;
		fader->SetResolution(0x14);
		fader->SetCallbackFunction(SndTickUpdate, this);
		bool prev = fader->StartPeriodic(0x14, 0);
		fader->GetScheduler()->SetPriority(4);
		SetFlag3D(prev);
	}
	return true;
}

#pragma code_seg(".text$009683EF")
bool cGZSndSys::Shutdown()
{
	shuttingDown = true;
	{
		cRZCriticalSectionHolder guard(lock60);
		if (fader)
			fader->Stop();
		if (unk58)
			unk58->Stop();
	}
	cRZCriticalSectionHolder guard(lock60);
	GetMsgSrvF179()->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xDB53383B);
	if (fader)
	{
		fader->Stop();
		delete fader;
		fader = 0;
	}
	if (unk58)
	{
		unk58->Stop();
		delete unk58;
		unk58 = 0;
	}
	{
		cRZCriticalSectionHolder g(lockB4);
		InterlockedIncrement(&busyAC);
		listA0.clear();
		listA4.clear();
		listA8.clear();
		InterlockedDecrement(&busyAC);
	}
	{
		cRZCriticalSectionHolder g(lock88);
		InterlockedIncrement(&soundsBusy);
		soundsBusy--;
		InterlockedIncrement(&pendingBusy);
		pendingBusy--;
		cRZAutoRefCount<cI206077D2> sound;
		InterlockedIncrement(&soundsBusy);
		tTargetList::iterator endA = soundsA.end();
		for (tTargetList::iterator it = soundsA.begin(); it != endA; ++it)
		{
			if ((*it)->QueryInterface(0x206077D2, (void **)sound.AsPPVoid()))
				sound->Kill();
		}
		tTargetList::iterator endB = soundsB.end();
		for (tTargetList::iterator it = soundsB.begin(); it != endB; ++it)
		{
			if ((*it)->QueryInterface(0x206077D2, (void **)sound.AsPPVoid()))
				sound->Kill();
		}
		InterlockedDecrement(&soundsBusy);
		soundsA.clear();
		soundsB.clear();
		pendingAddA.clear();
		pendingAddB.clear();
		pendingRemove.clear();
		InterlockedIncrement(&soundsBusy);
		soundsBusy--;
		InterlockedIncrement(&pendingBusy);
		pendingBusy--;
	}
	SetFlag3D(false);
	soundsA.clear();
	soundsB.clear();
	pendingAddA.clear();
	pendingAddB.clear();
	pendingRemove.clear();
	children.clear();
	listA0.clear();
	listA4.clear();
	listA8.clear();
	sections.clear();
	sinks.clear();
	objectD8.Assign(0);
	objectDC.Assign(0);
	master.Assign(0);
	return true;
}

#pragma code_seg()
