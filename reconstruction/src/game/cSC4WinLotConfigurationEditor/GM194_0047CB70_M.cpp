#include <string.h>
#include <string>
#include "cIGZWinMgr.h"
#include "cSC4WinLotConfigurationEditor.h"

#pragma code_seg(".text$0047CB70")
bool cSC4WinLotConfigurationEditor::DoShowHelpUI(int32_t topic)
{
	cRZString title("Help System");
	cRZString message("The answer to all your questions is:\nAsk Paul Pedriana");
	winMgr->GZMsgBox(message, title, 0, true, 0);
	return true;
}
#pragma code_seg()
