#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F6A00")
bool cSC4AudioScapeManager::DestroyLayer(uint32_t layerID)
{
	tLock lock(&mLayerSection);
	for (std::list<tLayer *>::iterator it = mLayers.begin(), last = mLayers.end(); it != last; ++it)
	{
		tLayer *layer = *it;
		layer->mFlags = 0;
		if (layer->mID == layerID)
		{
			if (!ClearLayer(layerID))
				return false;
			layer->UnregisterAllSounds();
			delete layer;
			mLayers.erase(it);
			return true;
		}
	}
	return false;
}
#pragma code_seg()
