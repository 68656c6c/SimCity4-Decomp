#include "cSC4MySim.h"

#pragma code_seg(".text$0042C940")
// The reason is the type of the last reported disaster when the building was lost in one, else 0.
void cSC4MySim::DoBuildingRemoved(cISC4BuildingOccupant *building, uint32_t reason)
{
	if (mState)
	{
		if (mResidence && mResidence == building)
		{
			if (reason)
			{
				mLastLocalDisaster = reason;
				UpdateVariables();
				PushEvent(0xAA4D2D64, 0);
				MoveOut();
				return;
			}
			PushEvent(0xAA48F5C1, 0);
			FindNewResidence();
			return;
		}
		if (mJob && mJob == building)
		{
			if (reason)
			{
				mLastLocalDisaster = reason;
				UpdateVariables();
				PushEvent(0xAA4D2D65, 0);
			}
			else
				PushEvent(0xCA48F879, 0);
			QuitJob();
		}
	}
}
#pragma code_seg()
