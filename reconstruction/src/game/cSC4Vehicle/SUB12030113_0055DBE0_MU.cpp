#include "cRZRandom.h"
#include "cSC4Vehicle.h"

extern cRZRandomSuper DAT_00b21d78_0055DBE0;

#pragma code_seg(".text$0055DBE0")
void cSC4Vehicle::ShowHeadlights(bool show, bool delayed)
{
	bool shown = headlights[0] != 0;
	if (shown == show)
		return;
	if (delayed)
	{
		float delay = (float)DAT_00b21d78_0055DBE0.RandomDoubleRangeUniform(0.2f, 15.0);
		headlightDelay = delay;
		if (!show)
			headlightDelay = -delay;
		return;
	}
	if (show)
	{
		// AsPPVoid() releases the old model first and gives the address of the pointer
		LoadAuxiliaryModel(kAuxiliaryModel1, reinterpret_cast<cIS3DModelInstanceAnimated **>(headlights[0].AsPPVoid()));
		LoadAuxiliaryModel(kAuxiliaryModel1, reinterpret_cast<cIS3DModelInstanceAnimated **>(headlights[1].AsPPVoid()));
		return;
	}
	RemoveModelInstance(headlights[0]);
	RemoveModelInstance(headlights[1]);
	headlights[0] = 0;
	headlights[1] = 0;
}
