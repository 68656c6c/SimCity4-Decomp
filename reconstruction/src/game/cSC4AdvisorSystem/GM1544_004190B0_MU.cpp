#include "cSC4AdvisorSystem.h"

// Passes the event to every advisor that subscribed to it.
#pragma code_seg(".text$004190B0")
bool cSC4AdvisorSystem::PushEvent(int32_t eventID, cISC4AdviceSubject *subject)
{
	tEventSubscribers::iterator it = mEventSubscribers.find(eventID);
	if (it != mEventSubscribers.end()) {
		for (tSubscribers::iterator advisor = it->second.begin(); advisor != it->second.end(); ++advisor)
			(*advisor)->PushEvent(eventID, subject);
	}
	return true;
}
#pragma code_seg()
