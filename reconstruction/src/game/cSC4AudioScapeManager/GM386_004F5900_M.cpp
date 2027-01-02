#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F5900")
void cSC4AudioScapeManager::tGroup::UpdatePositions()
{
	for (std::list<tSoundDef *>::iterator it = mSounds.begin(), last = mSounds.end(); it != last; ++it)
	{
		if (gSndSys)
			gSndSys->PostEvent(0xCA45190F, reinterpret_cast<uint32_t>(*it), (int)mCenter.x, (int)mCenter.y, (int)mCenter.z);
	}
}
#pragma code_seg()
