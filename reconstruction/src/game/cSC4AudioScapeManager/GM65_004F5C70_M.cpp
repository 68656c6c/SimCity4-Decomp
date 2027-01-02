#include "RZNodePool.h"
// called in this function, not expanded
template <> void cBlockPool<0x2000, 0x40000050>::Free(void *block);   // 0x004F5670
#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F5C70")
bool cSC4AudioScapeManager::tGroup::RemoveInstance(uint32_t instanceID)
{
	for (std::list<tInstance *>::iterator it = mInstances.begin(), last = mInstances.end(); it != last; ++it)
	{
		tInstance *instance = *it;
		if (instance->id == instanceID)
		{
			CenterRemovePosition(instance->position);
			gAudioScapePool.Free(instance);
			mInstances.erase(it);
			mInstanceCount--;
			return true;
		}
	}
	return false;
}
#pragma code_seg()
