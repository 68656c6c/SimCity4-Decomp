#include "cSC4AudioScapeManager.h"

extern float kOne_004F5520;   // 0x00B0989C, 1.0f

#pragma code_seg(".text$004F5520")
void cSC4AudioScapeManager::tGroup::CenterAddPosition(const cS3DVector3 &position)
{
	if (mPositionCount == 0)
		mPositionSum = position;
	else
		mPositionSum += position;
	++mPositionCount;
	float count = static_cast<float>(mPositionCount);
	mCenter = mPositionSum;
	mCenter *= kOne_004F5520 / count;
}
#pragma code_seg()
