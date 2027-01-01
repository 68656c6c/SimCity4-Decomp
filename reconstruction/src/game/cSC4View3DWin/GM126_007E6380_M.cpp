#include "cISC43DRender.h"
#include "cISC4Simulator.h"
#include "cSC4View3DWin.h"

#pragma code_seg(".text$007E6380")
bool cSC4View3DWin::SetZoomAndRotation(int32_t zoom, int32_t rotation)
{
	if (zoom < minZoom)
		zoom = minZoom;
	else if (zoom > maxZoom)
		zoom = maxZoom;
	bool changed = renderer->SetZoomAndRotation(zoom, rotation);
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
