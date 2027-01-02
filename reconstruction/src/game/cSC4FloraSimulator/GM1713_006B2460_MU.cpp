#include "cSC4FloraSimulator.h"

#pragma code_seg(".text$006B2460")
uint32_t cSC4FloraSimulator::GetFloraTypesByFamily(std::hash_set<unsigned long> &types, uint32_t family)
{
	int count = 0;
	std::map<uint32_t, std::vector<uint32_t> >::iterator it = mFloraFamilyMap.find(family);
	if (it != mFloraFamilyMap.end())
	{
		count = (int)it->second.size();
		for (int i = 0; i < count; i++)
			types.insert(reinterpret_cast<unsigned long &>(it->second[i]));
	}
	return count;
}
#pragma code_seg()
