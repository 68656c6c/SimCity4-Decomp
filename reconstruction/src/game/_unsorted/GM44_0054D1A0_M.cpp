#include "cSC4TrafficAutomataManager.h"

#pragma code_seg(".text$0054D1A0")
bool cSC4TrafficAutomataManager::IsTrainGroup(uint32_t group) const
{
	return group == 0x4005 || group == 0x4201 || group == 0x4203 || group == 0x4215 || group == 0x4216 || group == 0x4208 || group == 0x4217
		|| group == 0x422d || group == 0x422c || group == 0x422f || group == 0x422e || group == 0x4230 || group == 0x4233;
}
#pragma code_seg()
