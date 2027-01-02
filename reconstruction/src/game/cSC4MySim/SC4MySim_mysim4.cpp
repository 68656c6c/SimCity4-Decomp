// cSC4MySim: the queues of its balloons. Queue 1 holds the balloons of events, queue 2 the other ones.
#include "cSC4MySim.h"

#pragma code_seg(".text$00427490")
bool cSC4MySim::pop_balloon_queue(int32_t queue, int32_t flags)
{
	std::list<int32_t> &balloons = (queue == 1) ? mEventQueue : mAdviceQueue;
	int32_t index;
	if (balloons.empty() || (index = balloons.front()) < 0 || (uint32_t)index >= mBalloons.size())
		return false;
	cBalloonInfo *info = &mBalloons[index];
	if (!info->advice->CheckStatusFlags(flags))
		return false;
	info->nextDay = info->advice->AsISC4Advice()->GetFrequencyInDays() + mDay;
	info->advice->SetStatusFlags(7, false);
	balloons.pop_front();
	return true;
}

#pragma code_seg(".text$004275E0")
cISC4MySimBalloonAdvice *cSC4MySim::GetNextBalloonAdvice()
{
	return get_next_balloon(2);
}

#pragma code_seg(".text$004275F0")
cISC4MySimBalloonAdvice *cSC4MySim::GetNextBalloonEventAdvice()
{
	return get_next_balloon(1);
}

#pragma code_seg(".text$00427690")
void cSC4MySim::empty_all_balloon_queues()
{
	int32_t count = 1000;
	do
	{
		if (!pop_balloon_queue(1, 0xffff))
			break;
	} while (--count);
	count = 1000;
	do
	{
		if (!pop_balloon_queue(2, 0xffff))
			break;
	} while (--count);
}

#pragma code_seg(".text$004276E0")
void cSC4MySim::push_balloon_queue(int32_t queue, int32_t index)
{
	std::list<int32_t> &balloons = (queue == 1) ? mEventQueue : mAdviceQueue;
	if (mLocationShown)
	{
		if (index >= 0 && (uint32_t)index < mBalloons.size())
		{
			cBalloonInfo *info = &mBalloons[index];
			info->pushTime = mBalloonTime;
			info->nextDay = 0;
			info->advice->SetStatusFlags(1, true);
			balloons.push_back(index);
		}
	}
}

#pragma code_seg(".text$004288D0")
void cSC4MySim::HideLocation()
{
	mDispatch->StopTracking();
	empty_all_balloon_queues();
	mLocationShown = false;
}
#pragma code_seg()
