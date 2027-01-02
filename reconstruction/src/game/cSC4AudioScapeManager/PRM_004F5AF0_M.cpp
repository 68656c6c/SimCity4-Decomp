#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F5AF0")
bool cSC4AudioScapeManager::tGroup::_Stop(tSoundDef *sound)
{
	if (!sound)
		return false;
	if (!IsPlaying(sound))
		return true;
	for (std::list<tSoundDef *>::iterator it = mSounds.begin(), last = mSounds.end(); it != last; ++it)
	{
		tSoundDef *playing = *it;
		if (playing->soundID == sound->soundID)
		{
			if (gSndSys)
				gSndSys->PostEvent(0x6A451908, reinterpret_cast<uint32_t>(playing), 0, 0, 0);
			mSounds.erase(it);
			mSoundCount--;
			delete playing;
			return true;
		}
	}
	return true;
}
#pragma code_seg()
