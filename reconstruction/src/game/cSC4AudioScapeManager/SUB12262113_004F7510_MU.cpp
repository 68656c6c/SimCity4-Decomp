#include "RZNodePool.h"
// called in this function, not expanded
template <> void cBlockPool<0x2000, 0x40000050>::Free(void *block);   // 0x004F5670
#include "cSC4AudioScapeManager.h"

extern float kOne_004F7510;   // 0x00B0989C, 1.0f

#pragma code_seg(".text$004F7510")
bool cSC4AudioScapeManager::UpdateInstance(uint32_t layerID, uint32_t instanceID, const cS3DVector3 &position, float radius)
{
	tLock lock(&mLayerSection);
	for (std::list<tLayer *>::iterator l = mLayers.begin(), lastLayer = mLayers.end(); l != lastLayer; ++l)
	{
		tLayer *layer = *l;
		for (std::list<tGroup *>::iterator g = layer->mGroups.begin(), lastGroup = layer->mGroups.end(); g != lastGroup; ++g)
		{
			tGroup *group = *g;
			for (std::list<tInstance *>::iterator i = group->mInstances.begin(), lastInstance = group->mInstances.end(); i != lastInstance; ++i)
			{
				tInstance *instance = *i;
				if (instance->id == instanceID)
				{
					// (CenterRemovePosition 0x004F55A0, written out)
					if (group->mPositionCount != 0)
					{
						group->mPositionSum -= instance->position;
						group->mCenter = group->mPositionSum;
						group->mCenter *= kOne_004F7510 / static_cast<float>(group->mPositionCount--);
					}
					group->CenterAddPosition(position);
					instance->position = position;
					group->HandleSounds(layer);
					float dx = position.x - group->mCenter.x;
					float dy = position.y - group->mCenter.y;
					float dz = position.z - group->mCenter.z;
					if (sqrtf(dx * dx + dy * dy + dz * dz) <= radius + group->mRadius)
						return true;
					group->mInstances.erase(i);
					group->mInstanceCount--;
					if (group->mInstances.empty())
					{
						tGroup *emptyGroup = *g;
						if (emptyGroup && mSndSys)
						{
							emptyGroup->StopAllSounds();
							delete emptyGroup;
							layer->mGroups.erase(g);
							layer->mGroupCount--;
						}
					}
					if (!_AddInstanceToCorrectGroup(layer, 0, instance, position, radius, true))
					{
						FreePoolBlock<0x2000, 0x40000050>(gAudioScapePool, instance);
						return false;
					}
					return true;
				}
			}
		}
	}
	return true;
}
#pragma code_seg()
