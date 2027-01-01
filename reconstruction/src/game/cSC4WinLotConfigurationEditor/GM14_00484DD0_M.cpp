#include "cSC4LotConfigurationObject.h"
#include "cSC4WinLotConfigurationEditor.h"

#pragma code_seg(".text$00484DD0")
void cSC4WinLotConfigurationEditor::MirrorObject(cSC4LotConfigurationObject *object, uint32_t, uint32_t)
{
	if (object->type == 2)
	{
		object->hasRotationFlag = object->hasRotationFlag == 0;
		dataHasChanged = true;
		SetTitle();
		DrawCurrentLotConfiguration();
		InvalidateSelfAndParents();
	}
}
#pragma code_seg()
