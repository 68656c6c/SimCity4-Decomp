#include "cSC4MySim.h"

#pragma code_seg(".text$00427410")
cISC4MySimBalloonAdvice *cSC4MySim::GetCurrentBalloonAdvice() const
{
	cISC4MySimBalloonAdvice *advice = 0;
	if (!mAdviceQueue.empty())
	{
		std::list<int32_t>::const_iterator it = mAdviceQueue.begin();
		advice = mBalloons[*it].advice;
	}
	return advice;
}

#pragma code_seg(".text$00427440")
cISC4MySimBalloonAdvice *cSC4MySim::GetCurrentBalloonEventAdvice() const
{
	cISC4MySimBalloonAdvice *advice = 0;
	if (!mEventQueue.empty())
	{
		std::list<int32_t>::const_iterator it = mEventQueue.begin();
		advice = mBalloons[*it].advice;
	}
	return advice;
}
#pragma code_seg()
