#include "cSC4FireProtectionSimulator.h"

// Name is ours.
#pragma code_seg(".text$006ADB80")
cSC4FireProtectionSimulator *CreateFireProtectionSimulator()
{
	return new cSC4FireProtectionSimulator;
}
#pragma code_seg()
