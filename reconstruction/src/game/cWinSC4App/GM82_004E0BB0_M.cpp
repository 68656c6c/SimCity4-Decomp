#include "cIGZWinMgr.h"
#include "cWinSC4App.h"

// Only the constructor and the size are used here: the real class derives from cGZWinGenDlg.
class cSC4CheatCodeEntryDialog : public cGZWin
{
public:
	cSC4CheatCodeEntryDialog();   // 0x0079BD00
	char unknown_0xD8[0x120 - 0xD8];
};

#pragma code_seg(".text$004E0BB0")
bool cWinSC4App::ProcessCommand(uint32_t command)
{
	if (command == 0x2a9496c9)
	{
		cRZAutoRefCount<cSC4CheatCodeEntryDialog> dialog(new cSC4CheatCodeEntryDialog);
		winMgr->DoModalWin(dialog);
		winMgr->DestroyWindow(dialog);
	}
	return false;
}
#pragma code_seg()
