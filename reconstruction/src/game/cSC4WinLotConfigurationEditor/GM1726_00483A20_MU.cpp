#include "cSC4WinLotConfigurationEditor.h"

#pragma code_seg(".text$00483A20")
void cSC4WinLotConfigurationEditor::DoAddNewProp(bool showFamilies, bool showProps)
{
	if (currentTool != 3)
	{
		selectedIDs.clear();
		if (DoSelectPropFamiliesUI(selectedIDs, 0, showFamilies, showProps) && !selectedIDs.empty())
		{
			currentTool = 3;
			SetCursor(propCursor, true);
		}
	}
}
#pragma code_seg()
