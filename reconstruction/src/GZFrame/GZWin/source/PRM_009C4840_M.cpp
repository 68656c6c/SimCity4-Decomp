// flags: o1
// cGZWinSpinner: which button is at a point.
#include "cGZWinSpinner.h"

#pragma code_seg(".text$009C4840")
bool cGZWinSpinner::calc_mouse_pos(int32_t &pos, int32_t x, int32_t y)
{
	if (!IsPointInWindowWindowCoordinates(x, y))
	{
		pos = kMouseElsewhere;
		return false;
	}
	int32_t half = GetH() / 2;
	int32_t type = spinnerType;
	if (type == kTypeButtonsOnly || (type == kTypeButtonsRight && x >= GetW() - buttonWidth) || (type != kTypeButtonsRight && x <= buttonWidth))
		pos = (y >= half) + 1;   // kMouseUpButton or kMouseDownButton
	else
		pos = kMouseElsewhere;
	return true;
}
#pragma code_seg()
