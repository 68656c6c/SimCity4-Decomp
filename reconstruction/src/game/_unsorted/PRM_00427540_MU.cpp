#include "cSC4MySim.h"

#pragma code_seg(".text$00427540")
// The first advice of the queue that can be shown. Those before it are dropped.
cISC4MySimBalloonAdvice *cSC4MySim::get_next_balloon(int32_t queue)
{
	pop_balloon_queue(queue, 4);
	std::list<int32_t> &indices = (queue == 1) ? mEventQueue : mAdviceQueue;
	for (;;)
	{
		std::list<int32_t>::iterator it = indices.begin();
		if (it != indices.end())
		{
			int32_t index = *it;
			if (index >= 0 && (uint32_t)index < mBalloons.size())
			{
				cISC4MySimBalloonAdvice *advice = mBalloons[index].advice;
				if (!advice->CheckStatusFlags(4) && advice->GetRawTrigger())
					return advice;
			}
			pop_balloon_queue(queue, 0xffff);
		}
		else
			return 0;
	}
}
#pragma code_seg()
