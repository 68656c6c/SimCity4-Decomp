#include "cIGZVariant.h"
#include "cISC4Occupant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cSC4PowerSimulator.h"

#pragma code_seg(".text$006EB420")
bool cSC4PowerSimulator::GetOccupantPowerProduced(cISC4Occupant *occupant, uint32_t &powerProduced, uint32_t &powerUsed)
{
	cISCPropertyHolder *properties = occupant->AsPropertyHolder();
	if (properties->GetProperty(0x27812852))
	{
		powerProduced = GetCurrentPowerProduced(occupant);
		powerUsed = 0;
		const cISCProperty *property = properties->GetProperty(0x8d9763d);
		if (property)
			powerUsed = property->GetPropertyValue()->AsSint32();
		return true;
	}
	return false;
}
#pragma code_seg()
