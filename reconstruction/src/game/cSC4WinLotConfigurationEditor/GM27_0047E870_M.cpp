#include "cSC4WinLotConfigurationEditor.h"

#pragma code_seg(".text$0047E870")
void cSC4WinLotConfigurationEditor::TriggerLotConfigurationRedraw()
{
	DrawCurrentLotConfiguration();
	InvalidateSelfAndParents();
}
#pragma code_seg()
