#include "cSC4MySim.h"

#pragma code_seg(".text$004264C0")
// Takes the pylon away unless the Sim has been sent to it.
bool cSC4MySim::DispatchToolEnd()
{
	if (mDispatchToolActive && !mPylonLocked && mDispatch)
	{
		if (mPylon && mDispatch->GetState() == 2)
		{
			cSC4MySimDispatch::cLocation location(mDispatch->GetCurrentDestination());
			if (!is_pylon_location(location) || !location.mInThisCity)
				ReleasePylon();
		}
		else
			ReleasePylon();
	}
	mDispatchToolActive = false;
	return true;
}
#pragma code_seg()
