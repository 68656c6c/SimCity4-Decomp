#include "cSC4MySim.h"

#pragma code_seg(".text$00426EC0")
// Only a Sim that is at home is heard at night.
void cSC4MySim::PlayNightSound()
{
	if (mState == 2)
		PlayHomeSound(mIsMale ? 0x6a5fc4f2 : 0x4a5fc52a);
}
#pragma code_seg()
