#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F5B80")
bool cSC4AudioScapeManager::tGroup::StopAllSounds()
{
	for (std::list<tSoundDef *>::iterator it = mSounds.begin(), last = mSounds.end(); it != last; )
	{
		tSoundDef *sound = *it;
		if (gSndSys)
			gSndSys->PostEvent(0x6A451908, reinterpret_cast<uint32_t>(sound), 0, 0, 0);
		it = mSounds.erase(it);
		mSoundCount--;
		if (sound)
			delete sound;
	}
	return true;
}
#pragma code_seg()
