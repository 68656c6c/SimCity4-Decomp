#include "cISC43DRender.h"
#include "cISC4Simulator.h"
#include "cSC4View3DWin.h"

#pragma code_seg(".text$007E6220")
bool cSC4View3DWin::RotateLeft()
{
	bool changed = renderer->RotateLeft();
	if (changed)
	{
		if (!hiddenPauseActive && simulator)
		{
			hiddenPauseActive = true;
			simulator->HiddenPause();
		}
		hiddenPauseTimer.Restart();
	}
	return changed;
}
#pragma code_seg()
