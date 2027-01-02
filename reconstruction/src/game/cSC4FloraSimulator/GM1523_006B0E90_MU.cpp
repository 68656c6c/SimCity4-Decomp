#include "cSC4FloraSimulator.h"

#pragma code_seg(".text$006B0E90")
void cSC4FloraSimulator::GetAllFloraTypes(std::vector<uint32_t> &types)
{
	types.clear();
	std::vector<uint32_t>::const_iterator it = mFloraTypeArray.begin();
	std::vector<uint32_t>::const_iterator end = mFloraTypeArray.end();
	for (; it != end; ++it)
	{
		uint32_t type = *it;
		types.push_back(type);
	}
}
#pragma code_seg()
