#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F5A20")
bool cSC4AudioScapeManager::UnregisterLayerSound(uint32_t layerID, uint32_t soundID)
{
	tLayer *layer;
	if (!FindLayer(layerID, &layer))
		return false;
	mLayerSection.Lock();
	for (std::list<tSoundDef *>::iterator it = layer->mSounds.begin(); it != layer->mSounds.end(); ++it)
	{
		tSoundDef *sound = *it;
		if (sound->soundID == soundID)
		{
			layer->mSounds.erase(it);
			delete sound;
			mLayerSection.Unlock();
			return true;
		}
	}
	mLayerSection.Unlock();
	return false;
}
#pragma code_seg()
