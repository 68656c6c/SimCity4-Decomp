#include "cSC4TrafficAutomataManager.h"

#pragma code_seg(".text$0054D210")
bool cSC4TrafficAutomataManager::IsElevatedTrainGroup(uint32_t group) const
{
	return group == 0x422d || group == 0x422c;
}
#pragma code_seg()
