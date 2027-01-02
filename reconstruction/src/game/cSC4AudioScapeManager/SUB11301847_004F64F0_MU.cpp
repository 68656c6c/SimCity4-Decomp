#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F64F0")
bool cSC4AudioScapeManager::CreateLayer(const cIGZString &name, uint32_t layerID, uint32_t flags, float radius)
{
	tLock lock(&mLayerSection);
	std::list<tLayer *>::iterator last = mLayers.end();
	for (std::list<tLayer *>::iterator it = mLayers.begin(); it != last; ++it)
	{
		if ((*it)->mID == layerID)
			return false;
	}
	tLayer *layer = new tLayer;
	layer->mName.Copy(name);
	layer->mID = layerID;
	layer->mFlags = flags;
	layer->mRadius = radius;
	mLayers.push_back(layer);
	if (layer->mFlags & tLayer::kRegisterOwnSound)
		RegisterLayerSound(layerID, layerID, false, 0, 1, 0x7FFFFFFF);
	return true;
}
#pragma code_seg()
