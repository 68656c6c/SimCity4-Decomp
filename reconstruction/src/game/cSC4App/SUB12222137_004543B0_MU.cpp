#include "cIGZGraphicSystem.h"
#include "cISC4City.h"
#include "cSC4App.h"
#include "cWinSC4App.h"

// pauses the game while a dialog is up
class cSC4AutoGamePause
{
public:
	cSC4AutoGamePause(bool option0, bool option1, bool option2, bool option3);   // 0x005F9320
	~cSC4AutoGamePause();                                                        // 0x005F9360
	bool options[4];
};

namespace nSC4UI
{
	uint32_t DoScriptedModalDialog(uint32_t scriptID, uint32_t windowID);   // 0x0078E2F0, returns the id of the button pressed
}
bool RZIsKeyDownNow_004543B0(uint32_t key);                                 // 0x00891AE4

cIGZGraphicSystem *RZGetGraphicSystem();   // 0x00913C1A

#pragma code_seg(".text$004543B0")
bool cSC4App::RequestGoToRegionView(bool showDialog)
{
	if (showDialog)
	{
		cSC4AutoGamePause pause(false, true, true, true);
		if (mCity && mCity->IsSaveDisabled())
		{
			if (nSC4UI::DoScriptedModalDialog(0x4a89b3f2, 0x2a96ed21) != 0xea57da59)
				return false;
		}
		else
		{
			uint32_t button = nSC4UI::DoScriptedModalDialog(0x6a553aa4, 0xaa921f4f);
			if (button == 0x8a921f5b)
			{
				RunMessageServerPump(100, 500, 5000);
				RunMessageServer2Pump(100, 500, 5000);
				// (own stack slot in the binary: written as a byte, pushed as a dword)
				bool fastSave = RZIsKeyDownNow_004543B0(0x12);
				RequestSaveCity(false, fastSave);
			}
			else if (button != 0x8a921f65)
				return false;
		}
	}
	RZGetGraphicSystem()->Draw();
	RZGetGraphicSystem()->Draw();
	CloseCity();
	if (!mCity)
	{
		mAppWindow->DestroyCurrentScreen();
		mAppWindow->CreateRegionScreen();
	}
	return true;
}
#pragma code_seg()
