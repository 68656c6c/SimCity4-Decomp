#include "cSC4MySim.h"

#pragma code_seg(".text$004286C0")
// An event also pushes the balloons that wait for it.
void cSC4MySim::simulate_day_events()
{
	for (int32_t count = mEvents.size(); count != 0; --count)
	{
		std::pair<int32_t, cRZAutoRefCount<cIGZUnknown> > &event = mEvents.front();
		std::multimap<int32_t, int32_t>::iterator it = mEventBalloons.lower_bound(event.first);
		std::multimap<int32_t, int32_t>::iterator end = mEventBalloons.upper_bound(event.first);
		for (; it != end; ++it)
		{
			int32_t index = it->second;
			cBalloonInfo &info = mBalloons[index];
			cISC4Advice *advice = info.advice->AsISC4Advice();
			if (!info.advice->CheckStatusFlags(1))
			{
				if (info.advice->GetRawTrigger())
				{
					advice->SetEventSubject((cISC4AdviceSubject *)event.second.p);
					advice->SetFlags(0x10, true);
					if (mLocationShown && index >= 0 && (uint32_t)index < mBalloons.size())
					{
						cBalloonInfo &pushed = mBalloons[index];
						pushed.pushTime = mBalloonTime;
						pushed.nextDay = 0;
						pushed.advice->SetStatusFlags(1, true);
						mEventQueue.push_back(index);
					}
				}
			}
			else if (info.advice->GetRawTrigger())
			{
				advice->SetEventSubject((cISC4AdviceSubject *)event.second.p);
				advice->SetFlags(0x10, true);
			}
		}
	}
	cSC4Advisor::simulate_day_events();
}
#pragma code_seg()
