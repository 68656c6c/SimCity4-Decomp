#include "cISC424HourClock.h"
#include "cSC4MySim.h"

extern cISC424HourClock *DAT_00b43dbc;

#pragma code_seg(".text$00426CE0")
// Sends the Sim to work when it is at home, and home when it is at work or has just moved in.
bool cSC4MySim::DispatchCommute()
{
	if (mResidence)
	{
		int32_t state = mState;
		if (state == 2)
		{
			cSC4MySimDispatch::cLocation job(mDispatch->GetCurrentCommuteDestination());
			if (!job.mIsCommute || !job.IsValid())
			{
				job = cSC4MySimDispatch::cLocation();
				job.SetByCommute();
			}
			int32_t hour = DAT_00b43dbc->GetHour();
			if (hour < 8 || (job.mWaitMinutes = (17 - hour) * 60) < 0)
				job.mWaitMinutes = 5;
			mDispatch->AddDestinationLocation(job, 4);
		}
		else if (state == 3 || state == 1)
		{
			if (mState == 1)
				mDispatch->TeleportToCommuteLocation();
			cSC4MySimDispatch *dispatch = mDispatch;
			dispatch->AddDestinationLocation(dispatch->GetCurrentDefaultDestination(), 4);
		}
		return true;
	}
	return false;
}
#pragma code_seg()
