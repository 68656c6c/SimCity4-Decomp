#include "RZNodePool.h"
#include "cSC4PowerPoleOccupant.h"

extern cNodePool DAT_00b0c0c8_006499D0;

inline void *cSC4PowerPoleOccupant::operator new(size_t) { return TakePoolBlock(DAT_00b0c0c8_006499D0); }

#pragma code_seg(".text$0064E340")
cSC4PowerPoleOccupant *CreatePowerPoleOccupant()   // our name
{
	return new cSC4PowerPoleOccupant;
}
#pragma code_seg()
