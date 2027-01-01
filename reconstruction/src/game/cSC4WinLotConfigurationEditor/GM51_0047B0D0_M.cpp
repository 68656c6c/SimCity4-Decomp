#include "cSC4WinLotConfigurationEditor.h"

#pragma code_seg(".text$0047B0D0")
void cSC4WinLotConfigurationEditor::SelectFenceTool()
{
	if (currentTool != 8)
	{
		currentTool = 8;
		SetCursor(fenceCursor, true);
	}
}
#pragma code_seg()
