#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F6620")
bool cSC4AudioScapeManager::ClearAllLayers(uint32_t flags, bool keepGroups)
{
	tLock lock(&mLayerSection);
	for (std::list<tLayer *>::iterator it = mLayers.begin(), last = mLayers.end(); it != last; ++it)
	{
		tLayer *layer = *it;
		if ((layer->mFlags & flags) == flags)
		{
			std::list<tGroup *>::iterator lastGroup = layer->mGroups.end();
			std::list<tGroup *>::iterator g = layer->mGroups.begin();
			while (g != lastGroup)
			{
				(*g)->RemoveAllInstances();
				tGroup *group;
				if (!keepGroups)
				{
					// (does not go on to the next group if there is none here or no sound system)
					if ((group = *g) != 0 && mSndSys != 0)
					{
						group->StopAllSounds();
						delete group;
						g = layer->mGroups.erase(g);
						layer->mGroupCount--;
					}
				}
				else
					++g;
			}
		}
	}
	return true;
}
#pragma code_seg()
