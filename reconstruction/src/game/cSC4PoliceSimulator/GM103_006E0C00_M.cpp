#include "cGZPersistResourceKey.h"
#include "cISC4City.h"
#include "cISC4DisasterLayer.h"
#include "cSC4PoliceSimulator.h"

extern cISC4City *gCity_00B43CEC;

#pragma code_seg(".text$006E0C00")
bool cSC4PoliceSimulator::GetDispatchAutomataProperties(const cISC4Occupant *, uint32_t &unknown2, cGZPersistResourceKey &key, uint32_t &unknown4, const cS3DVector3 &)
{
	unknown2 = gCity_00B43CEC->GetDisasterLayer()->IsADisasterOngoing() ? 0x4207 : 0x4228;
	key.type = 0;
	key.group = 0;
	key.instance = 0;
	unknown4 = 0x11882;
	return true;
}
#pragma code_seg()
