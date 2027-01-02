#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F6050")
bool cSC4AudioScapeManager::tGroup::_Start(tSoundDef *sound)
{
	if (!sound)
		return false;
	if (!IsPlaying(sound))
	{
		tSoundDef *copy = new tSoundDef;
		*copy = *sound;
		mSounds.push_back(copy);
		++mSoundCount;
		_PostStart(copy->soundID, reinterpret_cast<uint32_t>(copy), copy->field_0x10, UpdateVolume());
	}
	return true;
}
#pragma code_seg()
