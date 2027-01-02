#include "cSC4MySim.h"

#pragma code_seg(".text$0042C8E0")
void cSC4MySim::FailCommute()
{
	QuitJob();
	PushEvent(0xca4553b7, 0);
	cSC4MySimDispatch::cLocation noJob;
	noJob.SetByCommute();
	mDispatch->SetCurrentCommuteDestination(noJob, true);
}
#pragma code_seg()
