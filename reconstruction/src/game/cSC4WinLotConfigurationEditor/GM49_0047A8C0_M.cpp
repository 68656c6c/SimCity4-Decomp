#include "cSC4WinLotConfigurationEditor.h"

#pragma code_seg(".text$0047A8C0")
void cSC4WinLotConfigurationEditor::CycleLotCondition()
{
	lotCondition = lotCondition + 1;
	if (lotCondition == 7)
		lotCondition = 0;
	Refresh3DView();
}
#pragma code_seg()
