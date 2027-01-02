#include "cSC4AudioScapeManager.h"

extern float DAT_00b21ae8;   // 0.0f, the filling of a vector without values

#pragma code_seg(".text$004F5CD0")
cSC4AudioScapeManager::tGroup::tGroup()
	: mCenter(0.0f, 0.0f, 0.0f), mPositionSum(DAT_00b21ae8), mPositionCount(0), mUseCount(0), mRadius(0.0f), mTimeLeft(0), mInstanceCount(0), mSoundCount(0), mVolume(0)
{
	for (int i = 0; i < kVolumeCount; i++)
	{
		mVolumes[i] = 0;
		mTargetVolumes[i] = 1024;
	}
}
#pragma code_seg()
