#include "cSC4PoliceSimulator.h"

// Name is ours.

#pragma code_seg(".text$006E2720")
cSC4PoliceSimulator *CreatePoliceSimulator()
{
	return new cSC4PoliceSimulator;
}
#pragma code_seg()
