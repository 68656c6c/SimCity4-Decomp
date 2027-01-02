#include "cISC4Occupant.h"
#include "cSC4FireProtectionSimulator.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006AD170")
void cSC4FireProtectionSimulator::ProtectionSetStationBaseCallNumber(cISC4Occupant *station, uint32_t callNumber)
{
	cSCPropertyHelp::SetPropertyValue(station->AsPropertyHolder(), 0x69b425dd, callNumber);
}
#pragma code_seg()
