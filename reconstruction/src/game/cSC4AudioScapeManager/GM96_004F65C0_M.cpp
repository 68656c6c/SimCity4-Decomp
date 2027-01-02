#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F65C0")
bool cSC4AudioScapeManager::ClearLayer(uint32_t layerID)
{
	mLayerSection.Lock();
	for (std::list<tLayer *>::iterator it = mLayers.begin(), last = mLayers.end(); it != last; ++it)
	{
		tLayer *layer = *it;
		if (layer->mID == layerID)
		{
			bool result = layer->Clear();
			mLayerSection.Unlock();
			return result;
		}
	}
	mLayerSection.Unlock();
	return false;
}
#pragma code_seg()
