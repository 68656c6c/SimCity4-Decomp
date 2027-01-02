#include "cSC4TrafficAutomataManager.h"

#pragma code_seg(".text$005538D0")
bool cSC4TrafficAutomataManager::DispatchResponseAutomata(uint32_t group, cISC4Occupant *occupant, uint32_t count, bool isLocal, uint8_t distance, uint32_t flags)
{
	bool added = false;
	if (occupant)
	{
		responseAutomata.push_back(tResponseAutomataInfo());
		tResponseAutomataInfo &info = responseAutomata.back();
		info.group = group;
		info.occupant = occupant;
		occupant->AddRef();
		info.count = count;
		info.isLocal = isLocal;
		info.distance = distance;
		info.flags = flags | 0x2000000;
		info.attempts = 0;
		info.delay = 0.0f;
		added = true;
	}
	return added;
}
#pragma code_seg()
