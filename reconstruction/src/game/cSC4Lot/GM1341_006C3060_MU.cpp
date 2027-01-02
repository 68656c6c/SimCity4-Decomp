#include "cSC4Lot.h"
#include "cSC4BusinessUnit.h"

#pragma code_seg(".text$006C3060")
bool cSC4Lot::Shutdown()
{
	if (mInitialized)
	{
		mInitialized = false;
		mPopulations.clear();
		mTravelPopulations.clear();
		mConfiguration.AsPPVoid();
		mTravelDesignate.AsPPVoid();
		if (mUnit)
		{
			mUnit->Remove(this);
			mUnit = 0;
		}
	}
	return true;
}
#pragma code_seg()
