#include <string>
#include <set>
#include "cISC4Advice.h"
#include "cISC4AdviceSubject.h"
#include "cISC4NeighborDeal.h"
#include "cRZString.h"
#include "cSC4Advisor.h"

class cIGZIStream;
class cIGZOStream;

// interface 0xEA3848BA of cSC4AdviceNeghborDeal
class cISC4AdviceNeighborDeal_00422B40 : public cISC4Advice
{
public:
	virtual void vfn_0x74_00422B40() = 0;
	virtual void vfn_0x78_00422B40() = 0;
	virtual int32_t GetNDType() = 0;                      // +0x7C
};

class cISC4AdviceSubjectX_00422B40;

class cSC4AdvisorUtility_00422B40 : public cSC4AdvisorBase
{
public:
	cSC4AdvisorUtility_00422B40() : mC0_00422B40(false) {}       // inline in the factory (0x00420DD0)
	virtual ~cSC4AdvisorUtility_00422B40() {}           // scalar deleting destructor at 0x00420E20

	virtual bool Init(int32_t id);             // 0x004229C0
	virtual bool Shutdown();                   // 0x00422AA0
	virtual uint32_t GetGZCLSID();             // 0x00420D30
	virtual bool DoMessage(cIGZMessage2 *msg); // 0x00422770
	virtual void simulate_day_events();        // 0x00422B40
	virtual void update_variables();           // 0x004220A0

protected:
	bool mC0_00422B40;                                  // +0xC0
};

#pragma code_seg(".text$00422B40")
void cSC4AdvisorUtility_00422B40::simulate_day_events()
{
	int count = (int)mEvents.size();
	std::multimap<int32_t, int32_t>::iterator it;
	std::multimap<int32_t, int32_t>::iterator end;
	while (count)
	{
		std::pair<int32_t, cRZAutoRefCount<cIGZUnknown> > &event = mEvents.front();
		bool handled = false;
		bool isDealEvent = event.first == 0x4a383049 || event.first == 0xaa383052 || event.first == 0x3a383059 || event.first == 0x0a383053;
		it = mEventAdvices.lower_bound(event.first);
		end = mEventAdvices.upper_bound(event.first);
		cISC4AdviceSubject *subject = (cISC4AdviceSubject *)(cIGZUnknown *)event.second;
		cRZAutoRefCount<cISC4Advice> usedAdvice;   // the last advice of this deal type that already shows another deal
		while (it != end)
		{
			int32_t index = (*it).second;
			cAdviceInfo *entry = &mAdvices[index];
			if (!isDealEvent)
			{
				if (!entry->advice->CheckFlags(2))
				{
					entry->lastMonth = mMonth;
					if (entry->advice->GetTrigger())
					{
						mCurrentAdvices[entry->advice] = index;
						entry->advice->SetEventSubject(subject);
						on_advice_activation(*entry);
					}
				}
				else
				{
					cRZAutoRefCount<cISC4AdviceSubject> oldSubject_00422B40(entry->advice->GetEventSubject());
					entry->advice->SetFlags(0x10, true);
					entry->advice->SetEventSubject(subject);
					if (!entry->advice->GetTrigger())
						entry->advice->SetEventSubject(oldSubject_00422B40);
				}
			}
			else if (!handled)
			{
				cRZAutoRefCount<cISC4NeighborDeal> deal;
				cRZAutoRefCount<cISC4AdviceNeighborDeal_00422B40> dealAdvice;
				entry->advice->QueryInterface(0xea3848ba, dealAdvice.AsPPVoid());
				dealAdvice->GetNDType();   // the original calls this here and drops the result
				if (subject && subject->GetObjectA() && subject->GetObjectA()->QueryInterface(0x0773fef1, deal.AsPPVoid())
					&& deal->GetType() == dealAdvice->GetNDType())
				{
					if (!entry->advice->CheckFlags(2))
					{
						entry->lastMonth = mMonth;
						if (entry->advice->GetTrigger())
						{
							entry->lastMonth = mMonth;
							mCurrentAdvices[entry->advice] = index;
							entry->advice->SetEventSubject(subject);
							on_advice_activation(*entry);
						}
						handled = true;
					}
					else
					{
						cISC4AdviceSubject *oldSubject_00422B40 = entry->advice->GetEventSubject();
						if (oldSubject_00422B40 && subject->GetObjectA() == oldSubject_00422B40->GetObjectA())
						{
							entry->advice->SetFlags(0x10, true);
							entry->advice->SetEventSubject(subject);
							handled = true;
						}
						else
						{
							usedAdvice = entry->advice;
						}
					}
				}
			}
			++it;
		}
		// a second deal of the same type gets a copy of the advice
		if (isDealEvent && !handled)
		{
			cRZAutoRefCount<cISC4Advice> newAdvice;
			if (usedAdvice && usedAdvice->Clone(&newAdvice.p))
			{
				cRZAutoRefCount<cISC4AdviceNeighborDeal_00422B40> newDealAdvice;
				if (newAdvice->GetTrigger())
				{
					if (newAdvice->QueryInterface(0xea3848ba, newDealAdvice.AsPPVoid()))
					{
						mAdvices.push_back(cAdviceInfo());
						mEventAdvices.insert(std::pair<const int32_t, int32_t>(newAdvice->GetEventID(), mAdvices.size() - 1));
						cAdviceInfo &entry = mAdvices.back();
						entry.advice = newAdvice;
						entry.lastMonth = mMonth;
						mCurrentAdvices[entry.advice] = mAdvices.size() - 1;
						entry.advice->SetEventSubject(subject);
						on_advice_activation(entry);
					}
				}
			}
		}
		mEvents.pop_front();
		--count;
	}
}
#pragma code_seg()
