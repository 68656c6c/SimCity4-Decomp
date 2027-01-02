#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F56B0")
int32_t cSC4AudioScapeManager::tGroup::SetVolume(uint32_t index, uint32_t volume)
{
	mVolumes[index] = volume;
	for (std::list<tSoundDef *>::iterator it = mSounds.begin(), last = mSounds.end(); it != last; ++it)
	{
		if (gSndSys)
			gSndSys->PostEvent(0x4A451915, reinterpret_cast<uint32_t>(*it), volume, 0, 0);
	}
	return mVolume;
}
#pragma code_seg()
