#include "RZNodePool.h"
// called in this function, not expanded
template <> void cBlockPool<0x2000, 0x40000050>::Free(void *block);   // 0x004F5670
#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F6B30")
bool cSC4AudioScapeManager::RemoveInstance(uint32_t layerID, uint32_t instanceID)
{
	tLock lock(&mLayerSection);
	std::list<tLayer *>::iterator last = mLayers.end();
	std::list<tLayer *>::iterator it;
	for (it = mLayers.begin(); it != last; ++it)
	{
		tLayer *layer;
		layer = *it;
		if (layer->mID == layerID)
		{
			std::list<tGroup *>::iterator lastGroup = layer->mGroups.end();
			for (std::list<tGroup *>::iterator g = layer->mGroups.begin(); g != lastGroup; g++)
			{
				tGroup *group = *g;
				if (!group->RemoveInstance(instanceID))
				{
					continue;
				}
				layer->mInstanceCount--;
				if (group)
					group->HandleSounds(layer);
				if (group->mInstances.empty())
				{
					tGroup *emptyGroup;
					emptyGroup = *g;
					if (emptyGroup && mSndSys)
					{
						emptyGroup->StopAllSounds();
						delete emptyGroup;
						layer->mGroups.erase(g);
						layer->mGroupCount--;
					}
				}
				return true;
			}
		}
	}
	return false;
}
#pragma code_seg()
