#include "cISC4Occupant.h"
#include "cISCPropertyHolder.h"
#include "cSC4PoliceSimulator.h"

#pragma code_seg(".text$006E01C0")
bool cSC4PoliceSimulator::IsPoliceStation(cISC4Occupant *pBuilding) const
{
	return pBuilding->AsPropertyHolder()->HasProperty(0x48d71ed2);
}
#pragma code_seg(".text$006E01E0")
bool cSC4PoliceSimulator::IsJail(cISC4Occupant *pBuilding) const
{
	return pBuilding->AsPropertyHolder()->HasProperty(0x48d71ee0);
}
#pragma code_seg()
