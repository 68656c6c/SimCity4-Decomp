#include "cSC4FloraSimulator.h"

#pragma code_seg(".text$006B0F10")
void cSC4FloraSimulator::GetAllFloraFamilyTypes(std::vector<uint32_t> &families)
{
	families.clear();
	std::map<uint32_t, std::vector<uint32_t> >::iterator it = mFloraFamilyMap.begin();
	std::map<uint32_t, std::vector<uint32_t> >::iterator end = mFloraFamilyMap.end();
	for (; it != end; ++it)
	{
		uint32_t family = it->first;
		families.push_back(family);
	}
}
#pragma code_seg()
