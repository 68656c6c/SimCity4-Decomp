#include "cSC4AdvisorSystem.h"

#pragma code_seg(".text$0041B370")
bool cSC4AdvisorSystem::SubscribeToEvent(int32_t eventID, cISC4Advisor *advisor)
{
	mEventSubscribers[eventID].insert(advisor);
	return true;
}
#pragma code_seg()
