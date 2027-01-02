#include "cSC4MySim.h"

#pragma code_seg(".text$00424DE0")
// True for a Sim in the city whose last sound was more than four seconds ago. Only then the time is kept, as that of the new sound.
bool cSC4MySim::RequestToPlaySound()
{
	uint32_t time = mSoundTimer.GetElapsedTime();
	if (mState && time - mLastSoundTime > 4)
	{
		mLastSoundTime = time;
		return true;
	}
	return false;
}
#pragma code_seg()
