#include "cSC4WinLotConfigurationEditor.h"

#pragma code_seg(".text$00483AA0")
void cSC4WinLotConfigurationEditor::DoAddNewLotBaseTexture()
{
	if (currentTool != 5)
	{
		selectedIDs.clear();
		if (DoSelectLotBaseTexturesUI(selectedIDs, 0) && !selectedIDs.empty())
		{
			currentTool = 5;
			SetCursor(textureCursor, true);
		}
	}
}
#pragma code_seg()
