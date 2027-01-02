#include "cSC4MySim.h"

#pragma code_seg(".text$00426C10")
// The Sim moves back when the new residence would make an advice send it to look for another one (0x6A47E79B, see DoScriptCommand).
bool cSC4MySim::ChangeResidence(cISC4BuildingOccupant *residence)
{
	cRZAutoRefCount<cISC4BuildingOccupant> oldResidence(mResidence);
	if (!TestForResidence(residence, false, false))
		return false;
	MoveOut();
	SetResidence(residence);
	if (CommandWouldTrigger(0x6A47E79B))
	{
		MoveOut();
		SetResidence(oldResidence);
	}
	if (mResidenceShown)
		ShowResidence();
	cSC4MySim *sim = this;   // the program uses the address of the whole object here
	sim->mTrackHandle = sim->mDispatch->mTrackHandle;
	if (mResidence != oldResidence)
	{
		if (mResidenceLot)
			mWealth = mResidenceLot->GetOccupantWealth();
		mState = 1;
		return true;
	}
	return false;
}
#pragma code_seg()
