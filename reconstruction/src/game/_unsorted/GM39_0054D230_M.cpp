#include "cSC4TrafficAutomataManager.h"

#pragma code_seg(".text$0054D230")
bool cSC4TrafficAutomataManager::IsMonorailGroup(uint32_t group) const
{
	return group == 0x422f || group == 0x422e;
}
#pragma code_seg()
