#include "cSC4FloraSimulator.h"
#include "cSC4StaticFloraData.h"

__forceinline uint32_t GetNextClusterType(uint32_t type)
{
	std::map<uint32_t, cSC4StaticFloraData *>::iterator it = cSC4FloraSimulator::mFloraDataMap.find(type);
	if (it == cSC4FloraSimulator::mFloraDataMap.end())
		return 0;
	return it->second->nextClusterType;
}

#pragma code_seg(".text$006B0DA0")
uint32_t cSC4FloraSimulator::AdvanceClusterType(uint32_t type1, uint32_t type2)
{
	uint32_t type;
	for (type = type1; type; type = GetNextClusterType(type))
		if (type == type2)
			return GetNextClusterType(type2);
	for (type = type2; type; type = GetNextClusterType(type))
		if (type == type1)
			return GetNextClusterType(type1);
	return 0;
}
#pragma code_seg()
