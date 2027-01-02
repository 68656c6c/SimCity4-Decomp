#include "cISC4AutomataScriptSystem.h"
#include "cSC4AutomataManager.h"

#pragma code_seg(".text$0050F930")
// Enters each group of buildings that the scripts ask for, with the count 0.
void cSC4AutomataManager::SeedTrackedBuildingsMap()
{
	std::list<uint32_t> &groups = scriptSystem->GetTrackBuildingGroups();
	std::list<uint32_t>::iterator end = groups.end();
	for (std::list<uint32_t>::iterator id = groups.begin(); id != end; ++id)
	{
		std::hash_map<uint32_t, int32_t>::const_iterator it = sourceBuildingCounts.find(*id);
		if (it == sourceBuildingCounts.end())
			sourceBuildingCounts.insert(std::pair<const uint32_t, int32_t>(*id, 0));
	}
}
#pragma code_seg()
