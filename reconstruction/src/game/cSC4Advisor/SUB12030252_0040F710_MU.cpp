#include "cIGZMessageServer2.h"
#include "cISC4Advice.h"
#include "cISC4AdviceSubject.h"
#include "cRZString.h"
#include "cRZMessage2Standard.h"
#include "cSC4Advisor.h"
#include "SC4MessageIDs.h"

extern cIGZMessageServer2 *gMessageServer_0040F710;   // 0x00B43CCC

__forceinline void SendNote_0040F710(cIGZUnknown *target, uint32_t type, uint32_t data)
{
	cRZAutoRefCount<cIGZUnknown> self;
	if (target && !target->QueryInterface(1, self.AsPPVoid()))
		return;
	cRZMessage2Standard *msg = new cRZMessage2Standard;
	if (msg)
		msg->AddRef();
	msg->SetType(type);
	msg->SetIGZUnknown(self);
	msg->SetData1(data);
	gMessageServer_0040F710->MessagePost(msg, false);
	msg->Release();
}

// the original expands this function in simulate_day_events
__forceinline void cSC4Advisor::on_advice_activation(cAdviceInfo &info)
{
	info.nextDay = 0;
	info.timeOutDay = info.advice->GetTimeOutInDays() + mDay;
	info.advice->SetFlags(2, true);
	info.advice->SetFlags(8, false);
	SendNote_0040F710(info.advice, kSC4MessageAdvisors_AdviceAdded, 0);
	int32_t cmd = info.advice->GetCommandID();
	if (cmd)
		SendNote_0040F710(static_cast<cRZUnknown *>(this), kSC4MessageAdvisors_AdviceCommand, cmd);
}

#pragma code_seg(".text$0040F710")
void cSC4Advisor::simulate_day_events()
{
	int n = (int)mEvents.size();
	while (n)
	{
		std::pair<int32_t, cRZAutoRefCount<cIGZUnknown> > &ev = mEvents.front();
		std::multimap<int32_t, int32_t>::iterator it = mEventAdvices.lower_bound(ev.first);
		std::multimap<int32_t, int32_t>::iterator end = mEventAdvices.upper_bound(ev.first);
		for (; it != end; ++it)
		{
			int32_t idx = (*it).second;
			cAdviceInfo *e = &mAdvices[idx];
			if (!e->advice->CheckFlags(2))
			{
				e->lastMonth = mMonth;
				e->advice->SetEventSubject((cISC4AdviceSubject *)(cIGZUnknown *)ev.second);
				if (e->advice->GetTrigger())
				{
					mCurrentAdvices[e->advice] = idx;
					on_advice_activation(*e);
				}
			}
			else
			{
				e->advice->SetFlags(0x10, true);
				if (e->advice->GetTrigger())
					e->advice->SetEventSubject((cISC4AdviceSubject *)(cIGZUnknown *)ev.second);
			}
		}
		mEvents.pop_front();
		--n;
	}
}
#pragma code_seg()
