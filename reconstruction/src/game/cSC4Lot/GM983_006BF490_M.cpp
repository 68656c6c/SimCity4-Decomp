#include "cSC4Lot.h"
#include "cISC4LotConfigurationManager.h"
#include "cISTETerrain.h"
#include "cRZRandom.h"

extern cISTETerrain *DAT_00b43cf4;
extern cISC4LotConfigurationManager *DAT_00b43d18;
extern bool DAT_00b49110;   // set by the first lot, nothing else uses it here
extern cRZRandomSuper g_b49120_6BF;

#pragma code_seg(".text$006BF490")
bool cSC4Lot::Init()
{
	if (!DAT_00b49110)
		DAT_00b49110 = true;

	if (!mInitialized)
	{
		mTravelJobs[0] = 0;
		mTravelJobs[1] = 0;
		mTravelJobs[2] = 0;
		cISTETerrain *terrain = DAT_00b43cf4;
		float center[3];
		GetCenter(center);
		SetAltitude(terrain->GetAltitude(center[0], center[2]));
		mInitialized = true;
	}
	if (mTripStrategyRoll == 0xff)
		mTripStrategyRoll = g_b49120_6BF.RandomUint32Uniform(100);
	// Read() leaves only the number of the configuration
	mConfiguration = 0;
	if (mConfigurationID)
		mConfiguration = DAT_00b43d18->GetLotConfiguration(mConfigurationID);
	mConfigurationID = 0;
	return true;
}
#pragma code_seg()
