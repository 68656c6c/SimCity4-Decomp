#include "cSC4EffectsManager.h"

#pragma code_seg(".text$0058F2E0")
int cSC4EffectsManager::FindEffectDesc(cEffectKey key)
{
	typedef std::hash_map<cEffectKey, int, cEffectKeyHash> cKeyMap;
	std::pair<cKeyMap::iterator, cKeyMap::iterator> range = effectsByKey.equal_range(key);
	int bestPriority = 0;
	int result = -1;
	for (cKeyMap::iterator it = range.first; it != range.second; ++it)
	{
		int index = (*it).second;
		unsigned int priority = effects[index].priority;
		if (priority <= effectPriorityLevel && (int)priority > bestPriority)
		{
			result = index;
			bestPriority = priority;
		}
	}
	return result;
}
#pragma code_seg()
