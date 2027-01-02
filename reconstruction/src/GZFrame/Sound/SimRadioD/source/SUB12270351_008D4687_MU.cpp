// flags: o1
// cRZRadio::Init with the declarations of its class.
// cRZRadio (service id 0x1D07B39F, ctor 0x008D35AB, size 0x90): the radio service.
// Bases: cRZSystemService (+0, cRZUnknown at +4), cIGZRadio (+0x1C, vtable 0x00ACC310),
// the sound event handler cISndHandler (+0x20, vtable 0x00ACC2FC). Methods that override cIGZRadio
// virtuals only are compiled with the secondary this. Names from the Mac build / gzcom.
#include <string>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZUnknown.h"
#include "models/RZSysServPtr.h"
#include "cIGZCOM.h"
#include "cIGZRadioStation.h"
#include "cRZRadio.h"

typedef unsigned int u32_008D4687;

// a radio station (cRZDiskRadioStation): slots 0-2 cIGZUnknown, then
class cIGZRadio;

// the radio sound object (+0x6C) and the interface 0x09D002D2 of it
template <class B, int N> struct IdxB_008D4687 {};
template <class B, int N> struct FillOn_008D4687 : FillOn_008D4687<B, N - 1> { virtual void f(IdxB_008D4687<B, N>) = 0; };
template <class B> struct FillOn_008D4687<B, 0> : B { };


// the framework (0x008793EC): slots 9-12
class cIGZSystemService;
class cIGZFramework2_008D4687
{
public:
	virtual void s00_008D4687() {}
	virtual void s01_008D4687() {}
	virtual void s02_008D4687() {}
	virtual void s03_008D4687() {}
	virtual void s04_008D4687() {}
	virtual void s05_008D4687() {}
	virtual void s06_008D4687() {}
	virtual void s07_008D4687() {}
	virtual void s08_008D4687() {}
	virtual void AddToTick(cIGZSystemService *service) {}
	virtual void RemoveFromTick_008D4687(cIGZSystemService *service) {}
	virtual void AddToOnIdle(cIGZSystemService *service) {}
	virtual void RemoveFromOnIdle_008D4687(cIGZSystemService *service) {}
};
cIGZFramework2_008D4687 *RZGetFramework();  // 0x008793EC


// message data (slots 9, 14, 28, 29 used) and the message itself

// smart pointers to services (game code instantiations, bound by address)
struct cSvcPtr91_008D4687
{
	cSvcPtr91_008D4687();    // 0x004302E0
	~cSvcPtr91_008D4687();   // 0x00430310
	cISndService *p;
};
class cIFinder_008D4687 : public cIGZUnknown
{
public:
	virtual void S3() = 0;
	virtual void S4() = 0;
	virtual void S5_008D4687() = 0;
	virtual void S6_008D4687() = 0;
	virtual void S7_008D4687() = 0;
	virtual void S8() = 0;
	virtual bool GetClassId(u32_008D4687 *out) = 0;
};
struct cFinderPtr_008D4687
{
	cFinderPtr_008D4687();    // 0x004EDFD0
	~cFinderPtr_008D4687();   // 0x004EDF00
	cIFinder_008D4687 *p;
};
cIGZCOM *GZCOM();class cIGZService0054B7D5;
class cIServiceE0203660_008D4687 { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
	virtual const char *GetPath() = 0;
};

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg(".text$008D4687")
bool cRZRadio::Init()
{
	cSvcPtr91_008D4687 server;
	if (!server.p)
		return false;
	SetSoundSystem(server.p);
	cRZSysServPtrGame<cIGZService0054B7D5, 0x0054B7D5, 0x441E5070> langSvc;
	SetField64(langSvc);
	if (!initialized)
	{
		if (!sound && messages)
		{
			cFinderPtr_008D4687 finder;
			u32_008D4687 clsid;
			if (!finder.p)
				return false;
			if (!finder.p->GetClassId(&clsid))
				return false;
			if (GZCOM()->GetClassObject(clsid, 0x206077d2, (void **)&sound))
				sound->Init();
		}
		cRZSysServPtrGame<cIServiceE0203660_008D4687, 0xE0203660, 0x2073215D> pathSvc;
		if (pathSvc)
		{
			cRZString dir(pathSvc->GetPath());
			dir = dir + cRZString("Res\\Music\\Radio\\");
			SetRadioDirectory(dir);
			SetupDiskStations();
			bool wasOn = on;
			initialized = true;
			if (wasOn)
			{
				on = false;
				TurnOn(true);
			}
		}
		if (messages)
			messages->RegisterEventHandler(this);
	}
	RZGetFramework()->AddToTick(this);
	RZGetFramework()->AddToOnIdle(this);
	return true;
}

#pragma code_seg()
