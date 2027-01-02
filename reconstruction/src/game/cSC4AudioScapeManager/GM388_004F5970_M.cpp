#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F5970")
bool cSC4AudioScapeManager::tGroup::IsPlaying(const tSoundDef *sound) const
{
	if (sound == 0)
		return false;
	for (std::list<tSoundDef *>::const_iterator it = mSounds.begin(), last = mSounds.end(); it != last; ++it)
	{
		if ((*it)->soundID == sound->soundID)
			return true;
	}
	return false;
}
#pragma code_seg()
