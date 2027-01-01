#include "cSC4WinLotConfigurationEditor.h"

#pragma code_seg(".text$0047B0A0")
void cSC4WinLotConfigurationEditor::SelectNetworkNodeTool()
{
	if (currentTool != 4)
	{
		currentTool = 4;
		SetCursor(networkNodeCursor, true);
	}
}
#pragma code_seg()
