#include "RZNodePool.h"
// called in this function, not expanded
template <> void cBlockPool<0x2000, 0x40000050>::Free(void *block);   // 0x004F5670
#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F5F20")
bool cSC4AudioScapeManager::tLayer::Clear()
{
	std::list<tGroup *>::iterator it = mGroups.begin();
	std::list<tGroup *>::iterator last = mGroups.end();
	while (it != last)
	{
		tGroup *group = *it;
		if (mFlags & kKeepGroups)
		{
			if (group->mPositionCount == 0)
			{
				group->StopAllSounds();
				delete group;
				--mGroupCount;
				it = mGroups.erase(it);
			}
			else
			{
				group->RemoveAllInstances();
				++it;
			}
		}
		else
		{
			group->RemoveAllInstances();
			group->StopAllSounds();
			delete group;
			--mGroupCount;
			it = mGroups.erase(it);
		}
	}
	mInstanceCount = 0;
	return true;
}
#pragma code_seg()
