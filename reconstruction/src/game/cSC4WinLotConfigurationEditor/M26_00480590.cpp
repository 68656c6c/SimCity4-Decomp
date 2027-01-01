#include "cSC4WinLotConfigurationEditor.h"

#pragma code_seg(".text$00480590")
void cSC4WinLotConfigurationEditor::SetDataHasChanged(bool changed)
{
	dataHasChanged = changed;
	SetTitle();
}
#pragma code_seg()
