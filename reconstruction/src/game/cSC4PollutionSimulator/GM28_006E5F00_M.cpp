#include "cSC4PollutionSimulator.h"

// Name is ours.

#pragma code_seg(".text$006E5F00")
cSC4PollutionSimulator *CreatePollutionSimulator()
{
	return new cSC4PollutionSimulator;
}
#pragma code_seg()
