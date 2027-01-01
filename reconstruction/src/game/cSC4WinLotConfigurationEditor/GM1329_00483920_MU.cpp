#include "cSC4WinLotConfigurationEditor.h"

#pragma code_seg(".text$00483920")
void cSC4WinLotConfigurationEditor::DoAddNewBuilding()
{
	if (currentTool != 1)
	{
		selectedIDs.clear();
		if (DoSelectBuildingFamiliesUI(selectedIDs, 0) && !selectedIDs.empty())
		{
			currentTool = 1;
			SetCursor(buildingCursor, true);
		}
	}
}
#pragma code_seg()
