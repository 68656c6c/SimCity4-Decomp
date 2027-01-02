#include "cSC4FloraSimulator.h"

#pragma code_seg(".text$006B2940")
// The name is a candidate of the 64-bit Mac table.
cISC4FloraSimulator *GZCOM_CreatecSC4FloraSimulator()
{
	return new cSC4FloraSimulator;
}
#pragma code_seg()
