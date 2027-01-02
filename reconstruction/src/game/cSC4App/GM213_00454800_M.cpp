#include "cIGZMessageServer2.h"
#include "cRZMessage2Standard.h"
#include "cSC4App.h"
#include "SC4MessageIDs.h"

class cSC4AutoGamePause   // pauses the game while it lives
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
extern cIGZMessageServer2 *DAT_00b43ccc;

#pragma code_seg(".text$00454800")
bool cSC4App::RequestQuitFromRegion(bool showDialog)
{
	if (showDialog)
	{
		cSC4AutoGamePause pause(false, true, true, true);
		if (nSC4UI::DoScriptedModalDialog(0x4a551b4c, 0xaa921f4f) == 0x8a921f70)
			return false;
	}
	cIGZMessageServer2 *messageServer = DAT_00b43ccc;
	cRZMessage2Standard *message = new cRZMessage2Standard;
	if (message)
		message->AddRef();
	message->SetType(kSC4MessageUnilateralQuit);   // DoMessage calls Quit for it
	messageServer->GeneralMessagePostToTarget(message, this);
	message->Release();
	return true;
}
#pragma code_seg()
