#include "cIGZMessageServer2.h"
#include "cISC4City.h"
#include "cRZMessage2Standard.h"
#include "cSC4App.h"
#include "SC4MessageIDs.h"

// pauses the game while a dialog is up
class cSC4AutoGamePause_004546B0
{
public:
	cSC4AutoGamePause_004546B0(bool option0, bool option1, bool option2, bool option3);   // 0x005F9320
	~cSC4AutoGamePause_004546B0();                                                        // 0x005F9360
	bool options[4];
};

namespace nSC4UI
{
	uint32_t DoScriptedModalDialog(uint32_t scriptID, uint32_t windowID);   // 0x0078E2F0, returns the id of the button pressed
}
bool RZIsKeyDownNow_004546B0(uint32_t key);                                 // 0x00891AE4

extern cIGZMessageServer2 *gMessageServer_004546B0;   // 0x00B43CCC

// answers of the "save before quitting" dialog
const uint32_t kSaveAndQuit = 0x8a921f5b;
const uint32_t kQuitWithoutSaving = 0x8a921f65;

#pragma code_seg(".text$004546B0")
bool cSC4App::RequestQuit(bool showDialog, bool saveFirst)
{
	cSC4AutoGamePause_004546B0 pause_004546B0(false, true, true, true);
	if (mCity && mCity->IsSaveDisabled())
	{
		if (showDialog && nSC4UI::DoScriptedModalDialog(0x4a89b3f2, 0x2a96ed21) != 0xea57da59)
			return false;
	}
	else
	{
		uint32_t button;
		if (showDialog)
			button = nSC4UI::DoScriptedModalDialog(0x0a55161d, 0xaa921f4f);
		else if (saveFirst)
			button = kSaveAndQuit;
		else
			button = kQuitWithoutSaving;
		if (button == kSaveAndQuit)
		{
			RunMessageServerPump(100, 500, 5000);
			RunMessageServer2Pump(100, 500, 5000);
			bool fastSave = RZIsKeyDownNow_004546B0(0x12);
			RequestSaveCity(false, fastSave);
		}
		else if (button != kQuitWithoutSaving)
			return false;
	}

	cIGZMessageServer2 *server = gMessageServer_004546B0;
	cRZMessage2Standard *message = new cRZMessage2Standard;
	if (message)
		message->AddRef();
	message->SetType(kSC4MessageUnilateralQuit);
	server->GeneralMessagePostToTarget(message, this);
	message->Release();
	return true;
}
#pragma code_seg()
