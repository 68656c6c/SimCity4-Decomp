#include "cSC4Vehicle.h"

#pragma code_seg(".text$0055DD10")
bool cSC4Vehicle::ShowMotionBlur(bool show)
{
	if (show != CheckAutomataFlag(0x80000))
	{
		SetAutomataFlag(0x80000, show);
		if (!show)
			ClearMotionBlur();
	}
	return true;
}
#pragma code_seg()
