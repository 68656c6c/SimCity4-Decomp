#include "cSC4WinLotConfigurationEditor.h"

#pragma code_seg(".text$004893E0")
bool cSC4WinLotConfigurationEditor::DoEditMouseDownR(int32_t x, int32_t y, uint32_t flags)
{
	if (currentTool != 0)
		return true;
	cSC4LotConfigurationObject *object;
	int32_t hit = DoHitTest(x, y, flags, object);
	if (hit == 0)
	{
		DoEditAreaMenu(x, y);
		return true;
	}
	if (hit == 1)
	{
		DoEditAreaMenu(x, y);
		return true;
	}
	if (hit == 2)
	{
		DoLotFoundationMenu(x, y);
		return true;
	}
	if (hit == 3)
	{
		DoFenceMenu(x, y);
		return true;
	}
	if (hit >= 100)
		DoLotConfigurationObjectMenu(x, y, object);
	return true;
}
#pragma code_seg()
