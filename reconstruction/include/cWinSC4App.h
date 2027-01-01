#ifndef SC4_CWINSC4APP_H
#define SC4_CWINSC4APP_H
// cWinSC4App: the main window of the game, 0x158 bytes. The constructor 0x004E0EE0 stores the class tables 0x00A92F28 (+0) and 0x00A92F18 (+0xD8).
// Names of the functions: the Mac build, unless the line says otherwise. The names of the fields are ours.
#include <stddef.h>
#include "cGZWin.h"
#include "cIGZMessageTarget2.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cRZTimer.h"

class cIGZGraphicSystem; class cIGZGraphicSystem2; class cSC4App; class cSC4View3DWin;

class cWinSC4App : public cGZWin, public cIGZMessageTarget2
{
public:
	cWinSC4App(cSC4App *app);   // 0x004E0EE0

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x004E08C0
	virtual uint32_t AddRef();   // 0x007BE160
	virtual uint32_t Release();   // 0x007BE170
	virtual bool DoMessage(cGZMessage &msg);   // 0x004E0A70
	virtual bool DoMessage(cIGZMessage2 *msg);   // 0x004E0EB0
	virtual bool Init();   // 0x004E1060
	virtual bool Shutdown();   // 0x004E0970
	virtual bool GZPaint();   // 0x004E0910
	virtual ~cWinSC4App();   // 0x004E0FF0

	cSC4View3DWin *View3D();   // 0x004E0960
	bool ProcessCommand(uint32_t command);   // 0x004E0BB0
	bool CreateIntroVideoScreen();   // 0x004E0C20, our name after the class of the screen; the Mac list has CreateSplashScreen here
	bool CreateSplashScreen();   // 0x004E0CB0
	bool CreateRegionScreen();   // 0x004E0D40
	bool CreateCityScreen();   // 0x004E0DD0
	bool DestroyCurrentScreen();   // 0x004E0E70

	cSC4App *mApp;                               // +0xDC
	uint32_t field_0xE0;
	cIGZGraphicSystem *mGraphicSystem;           // +0xE4
	cIGZGraphicSystem2 *mGraphicSystem2;         // +0xE8
	cRZAutoRefCount<cGZWin> mScreen;             // +0xEC, the screen that is shown: intro, splash, region or city
	cSC4View3DWin *mView3D;                      // +0xF0, set while the city screen is shown
	cIGZUnknown *field_0xF4;
	cIGZUnknown *field_0xF8;
	uint32_t field_0xFC;
	cRZTimer mFrameTimer;                        // +0x100
	float mFrameRate;                            // +0x118
	cRZString field_0x11C;
	uint32_t field_0x130[8];                     // +0x130, 1000000 each at the start
	uint32_t mFrameCount;                        // +0x150
	cRZAutoRefCount<cIGZUnknown> field_0x154;
};

struct cWinSC4AppLayout   // checks at compile time, no code
{
	typedef char AtApp[offsetof(cWinSC4App, mApp) == 0xDC ? 1 : -1];
	typedef char AtFrameTimer[offsetof(cWinSC4App, mFrameTimer) == 0x100 ? 1 : -1];
	typedef char AtFrameCount[offsetof(cWinSC4App, mFrameCount) == 0x150 ? 1 : -1];
	typedef char Size[sizeof(cWinSC4App) == 0x158 ? 1 : -1];
};

#endif
