#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F5BF0")
bool cSC4AudioScapeManager::tGroup::RemoveAllInstances()
{
	for (std::list<tInstance *>::iterator it = mInstances.begin(), last = mInstances.end(); it != last; mInstanceCount--)
	{
		gAudioScapePool.Free(*it);
		it = mInstances.erase(it);
	}
	mPositionCount = 0;
	return true;
}
#pragma code_seg()
