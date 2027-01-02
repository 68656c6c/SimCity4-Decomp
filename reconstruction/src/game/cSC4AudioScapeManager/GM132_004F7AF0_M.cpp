#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F7AF0")
bool cSC4AudioScapeManager::GetDistributedGroupPositionsAvg(uint32_t layerID, SC4Rect<float> &rect, cS3DVector3 *positions, int32_t &count, int32_t &total, bool clip)
{
	mLayerSection.Lock();
	// (the layer takes the place of its ID)
	if (FindLayer(layerID, reinterpret_cast<tLayer **>(&layerID)))
	{
		bool result = _GetDistributedGroupPositionsAvg(reinterpret_cast<tLayer *>(layerID), rect, positions, count, total, clip);
		mLayerSection.Unlock();
		return result;
	}
	count = 0;
	mLayerSection.Unlock();
	return false;
}
#pragma code_seg()
