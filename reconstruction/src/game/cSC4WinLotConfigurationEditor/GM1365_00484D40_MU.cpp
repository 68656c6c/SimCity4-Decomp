#include "cSC4LotConfigurationObject.h"
#include "cSC4WinLotConfigurationEditor.h"

#pragma code_seg(".text$00484D40")
void cSC4WinLotConfigurationEditor::RotateObject(cSC4LotConfigurationObject *object, uint32_t, uint32_t)
{
	uint8_t *orientation = &object->orientation;
	*orientation = (uint8_t)(*orientation + 1) % 4;
	float width = object->maximumX - object->minimumX;
	float halfDepth = (object->maximumZ - object->minimumZ) * 0.5f;
	object->minimumX = object->x - halfDepth;
	float halfWidth = width * 0.5f;
	object->minimumZ = object->z - halfWidth;
	object->maximumX = halfDepth + object->x;
	object->maximumZ = halfWidth + object->z;
	dataHasChanged = true;
	SetTitle();
	DrawCurrentLotConfiguration();
	InvalidateSelfAndParents();
}
#pragma code_seg()
