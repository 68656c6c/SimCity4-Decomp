#include "RZNodePool.h"
// called in this function, not expanded
template <> void cBlockPool<0x2000, 0x40000050>::Free(void *block);   // 0x004F5670
#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F67C0")
bool cSC4AudioScapeManager::OnTick(uint32_t)
{
	tLock fadingLock(&mFadingSection);
	uint32_t now = mTimer.GetElapsedTime();
	uint32_t elapsed = now - mLastTick;
	mLastTick = now;
	for (std::list<tGroup *>::iterator it = mFadingGroups.begin(), last = mFadingGroups.end(); it != last; )
	{
		tGroup *group = *it;
		if (group == 0)
			return false;
		const uint32_t *step = elapsed < group->mTimeLeft ? &elapsed : &group->mTimeLeft;
		if ((group->mTimeLeft -= *step) == 0)
		{
			group->StopAllSounds();
			it = mFadingGroups.erase(it);
			delete group;
		}
		else
			++it;
	}
	tLock layerLock(&mLayerSection);
	for (std::list<tLayer *>::iterator l = mLayers.begin(), lastLayer = mLayers.end(); l != lastLayer; ++l)
	{
		tLayer *layer = *l;
		for (std::list<tGroup *>::iterator g = layer->mGroups.begin(), lastGroup = layer->mGroups.end(); g != lastGroup; ++g)
		{
			tGroup *group = *g;
			int i;
			for (i = 0; i < tGroup::kVolumeCount; i++)
			{
				if (group->mVolumes[i] != group->mTargetVolumes[i])
					break;
			}
			if (i < tGroup::kVolumeCount)
			{
				// a seventh of the way at each tick
				for (i = 0; i < tGroup::kVolumeCount; i++)
				{
					int32_t difference = group->mTargetVolumes[i] - group->mVolumes[i];
					int32_t step = difference / 7;
					if (step == 0)
					{
						step = difference;
						if (step == 0)
							continue;
					}
					group->SetVolume(i, group->mVolumes[i] + step);
				}
			}
		}
	}
	return true;
}
#pragma code_seg()
