#include "cSC4AudioScapeManager.h"

extern float G_b0989c_004F55A0;   // 0x00B0989C, 1.0f

#pragma code_seg(".text$004F55A0")
void cSC4AudioScapeManager::tGroup::CenterRemovePosition(const cS3DVector3 &position)
{
	if (mPositionCount)
	{
		mPositionSum -= position;
		mCenter = mPositionSum;
		mCenter *= G_b0989c_004F55A0 / static_cast<float>(mPositionCount--);
	}
}
#pragma code_seg()
