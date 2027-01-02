#include "cSC4PowerSimulator.h"

// Name is ours.

#pragma code_seg(".text$006F00D0")
cSC4PowerSimulator *CreatePowerSimulator()
{
	return new cSC4PowerSimulator;
}
#pragma code_seg()
