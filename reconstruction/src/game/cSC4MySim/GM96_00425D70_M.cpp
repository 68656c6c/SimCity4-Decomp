#include "cSC4MySim.h"

#pragma code_seg(".text$00425D70")
bool cSC4MySim::ChangeJob(cISC4BuildingOccupant *job)
{
	cSC4MySimDispatch::cLocation location;
	location.SetByOccupant(job->AsOccupant());
	cSC4MySimDispatch *dispatch = mDispatch;
	location.mIsCommute = true;
	return dispatch->SetCurrentCommuteDestination(location, true);
}
#pragma code_seg()
