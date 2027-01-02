#include <math.h>
#include "cSC4Vehicle.h"
#pragma intrinsic(fabs)

#pragma code_seg(".text$0055BA20")
bool cSC4Vehicle::DoAnimationTick(uint32_t time, float elapsed)
{
	if (CheckAutomataFlag(0x80000))
		UpdateMotionBlur(elapsed);
	bool result = cSC4TrafficAutomaton::DoAnimationTick(time, elapsed);
	if (!((float)fabs(headlightDelay) < 0.0001f))
	{
		if (headlightDelay < 0.0f)
		{
			headlightDelay = elapsed * 0.001f + headlightDelay;
			if (headlightDelay >= 0.0f)
			{
				headlightDelay = 0.0f;
				ShowHeadlights(false, false);
			}
		}
		else
		{
			headlightDelay = headlightDelay - elapsed * 0.001f;
			if (headlightDelay <= 0.0f)
			{
				headlightDelay = 0.0f;
				ShowHeadlights(true, false);
			}
		}
	}
	UpdateGhostModel();
	return result;
}
#pragma code_seg()
