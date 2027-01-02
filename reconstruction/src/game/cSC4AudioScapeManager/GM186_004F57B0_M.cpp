#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F57B0")
bool cSC4AudioScapeManager::GetGroupPositions(uint32_t layerID, cS3DVector3 *positions, int32_t &count, int32_t &total)
{
	cIGZCriticalSection *section = &mLayerSection;
	section->Lock();
	for (std::list<tLayer *>::iterator it = mLayers.begin(), last = mLayers.end(); it != last; ++it)
	{
		tLayer *layer = *it;
		if (layer->mID == layerID)
		{
			int32_t left = layer->mGroupCount;
			if (left > count)
			{
				section->Unlock();
				return false;
			}
			count = left;
			total = layer->mInstanceCount;
			for (std::list<tGroup *>::iterator g = layer->mGroups.begin(), lastGroup = layer->mGroups.end(); g != lastGroup; ++g)
			{
				if (left-- == 0)
					break;
				*positions = (*g)->mCenter;
				positions++;
			}
			section->Unlock();
			return true;
		}
	}
	section->Unlock();
	return false;
}
#pragma code_seg()
