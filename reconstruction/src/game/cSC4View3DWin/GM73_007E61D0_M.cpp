#include "cISC43DRender.h"
#include "cISC4Simulator.h"
#include "cSC4View3DWin.h"

#pragma code_seg(".text$007E61D0")
bool cSC4View3DWin::SetRotation(int32_t rotation)
{
	bool changed = renderer->SetRotation(rotation);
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
