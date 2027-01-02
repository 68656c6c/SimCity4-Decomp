#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F5860")
bool cSC4AudioScapeManager::IsNewInstance(tLayer *layer, uint32_t instanceID)
{
	std::list<tGroup *>::iterator lastGroup = layer->mGroups.end();
	for (std::list<tGroup *>::iterator g = layer->mGroups.begin(); g != lastGroup; ++g)
	{
		tGroup *group = *g;
		std::list<tInstance *>::iterator last = group->mInstances.end();
		for (std::list<tInstance *>::iterator it = group->mInstances.begin(); it != last; ++it)
		{
			if ((*it)->id == instanceID)
				return false;
		}
	}
	return true;
}
#pragma code_seg()
