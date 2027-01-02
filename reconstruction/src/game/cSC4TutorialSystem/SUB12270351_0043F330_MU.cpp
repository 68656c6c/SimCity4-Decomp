// flags: /O2 /G6
#include "cRZAutoRefCount.h"
#include "cIGZMessageServer.h"
#include "cIGZMessageTarget.h"
#include "gzcom.h"
#include "cISC4TutorialSystem.h"
#include "cIGZMessageTarget2.h"
#include "SC4MessageIDs.h"

class cIGZCheatCodeManager_0043F330 : public cIGZUnknown
{
public:
	virtual bool RegisterCheatCode_0043F330(unsigned long id, const void *name) = 0;
	virtual bool UnregisterCheatCode(unsigned long id) = 0;
	virtual bool AddNotification_0043F330(cIGZMessageTarget2 *target, unsigned long id) = 0;
	virtual bool RemoveNotification(cIGZMessageTarget2 *target, unsigned long id) = 0;
};

class cSC4TutorialUIWinProc_0043F330 : public cIGZUnknown
{
public:
	void Shutdown();   // 0x00442C80
};

extern cIGZCheatCodeManager_0043F330 *gpCheatCodeManager_0043F330;   // 0x00B43CAC
extern cIGZMessageServer *gpMessageServer_0043F330;         // 0x00B43CCC

class cSC4TutorialSystem_0043F330 : public cISC4TutorialSystem, public cIGZMessageTarget, public cIGZMessageTarget2
{
public:
	virtual bool Shutdown();
	void CloseWindow_0043F330()
	{
		if (window)
		{
			window->Shutdown();
			window->Release();
			window = 0;
		}
	}

	char pad_0x0c[0x34];
	cRZAutoRefCount<cSC4TutorialUIWinProc_0043F330> window;   // +0x40
};

#pragma code_seg(".text$0043F330")
bool cSC4TutorialSystem_0043F330::Shutdown()
{
	cIGZCheatCodeManager_0043F330 *cheats = gpCheatCodeManager_0043F330;
	if (cheats)
	{
		cheats->RemoveNotification(this, 0);
		cheats->UnregisterCheatCode(0x6a382baf);
	}
	if (window)
	{
		window->Shutdown();
		window->Release();
		window = 0;
	}
	cIGZMessageServer *server = gpMessageServer_0043F330;
	if (server)
	{
		server->RemoveNotification(this, kSC4MessageTutorial_EndTutorial);
		server->RemoveNotification(this, kSC4MessagePostCityInitComplete);
		server->RemoveNotification(this, kSC4MessagePreSave);
	}
	return true;
}
#pragma code_seg()
