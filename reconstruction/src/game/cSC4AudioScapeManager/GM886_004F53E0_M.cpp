#include "cIGZFramework.h"
#include "cSC4AudioScapeManager.h"

cIGZFramework *RZGetFramework();

// a system service, released at the end of the block
template <class T, uint32_t iid, uint32_t srvid> class cRZSysServPtr_004F53E0
{
public:
	__forceinline cRZSysServPtr_004F53E0()
	{
		srv = 0;
		cIGZFramework *framework = RZGetFramework();
		if (framework)
			framework->GetSystemService(srvid, iid, reinterpret_cast<void **>(&srv));
	}
	~cRZSysServPtr_004F53E0();   // 0x00430310 for the sound system, 0x004EDF00 for the sound manager

	T *srv;
};

#pragma code_seg(".text$004F53E0")
bool cSC4AudioScapeManager::Init()
{
	if (mInitialized)
		return true;
	cRZSysServPtr_004F53E0<cIGZSndSys, 0x106077D2, 0x23CECBA0> sndSys;
	if (!sndSys.srv)
		return false;
	mSndSys = sndSys.srv;
	gSndSys = sndSys.srv;
	cRZSysServPtr_004F53E0<cIGZUnknown, 0x3AF85BB7, 0x1AF85BFB> soundManager;
	if (!soundManager.srv)
		return false;
	mSoundManager = soundManager.srv;
	cIGZFramework *framework = RZGetFramework();
	if (!framework)
		return false;
	framework->AddSystemService(this);
	framework->AddToTick(this);
	mTimer.Start();
	mInitialized = true;
	return true;
}
#pragma code_seg()
