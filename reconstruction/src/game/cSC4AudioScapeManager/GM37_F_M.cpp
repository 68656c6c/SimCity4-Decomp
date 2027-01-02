#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F5AB0")
bool cSC4AudioScapeManager::tLayer::UnregisterAllSounds()
{
	for (std::list<tSoundDef *>::iterator it = mSounds.begin(), last = mSounds.end(); it != last; )
	{
		if (*it)
			delete *it;
		it = mSounds.erase(it);
	}
	return true;
}
#pragma code_seg()
