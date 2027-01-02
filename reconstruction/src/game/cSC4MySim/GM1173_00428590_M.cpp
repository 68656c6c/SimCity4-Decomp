#include "cSC4MySim.h"

extern const float gBalloonFraction;   // 0x00A84FF8, 1/7, the part of the balloons that is looked at in one call
extern const float gFloatMax;          // 0x00A81228, 1.0f in spite of its name

#pragma code_seg(".text$00428590")
// Puts the balloons whose advice holds into the advice queue: a part of them in each call, in turn, or all of them.
void cSC4MySim::simulate_balloons(bool all)
{
	if (mLocationShown)
	{
		int32_t size = mBalloons.size();
		if (size)
		{
			int32_t count = (int32_t)(size * gBalloonFraction + gFloatMax);
			if (all)
				count = size;
			ActivateLuaContext();
			if (count)
			{
				for (int32_t i = count; i; --i)
				{
					if (mNextBalloon >= size)
						mNextBalloon = 0;
					cBalloonInfo *info = &mBalloons[mNextBalloon];
					cISC4Advice *advice = info->advice->AsISC4Advice();
					if (!info->advice->CheckStatusFlags(1) && !advice->CheckFlags(0x40))
					{
						if (info->nextDay <= mDay || all)
						{
							if (info->advice->GetRawTrigger())
								push_balloon_queue(2, mNextBalloon);
							else
								info->nextDay = info->advice->AsISC4Advice()->GetFrequencyInDays() + mDay;
						}
					}
					mNextBalloon++;
				}
			}
		}
	}
}
#pragma code_seg()
