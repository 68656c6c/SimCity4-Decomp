#include "cIGZVariant.h"
#include "cISC4Occupant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cSC4PowerSimulator.h"

#pragma code_seg(".text$006EB0D0")
bool cSC4PowerSimulator::GetOccupantPowerConsumed(cISC4Occupant *occupant, uint32_t &powerConsumed)
{
	const cISCProperty *property = occupant->AsPropertyHolder()->GetProperty(0x27812854);
	if (property)
	{
		powerConsumed = property->GetPropertyValue()->AsUint32();
		return true;
	}
	return false;
}
#pragma code_seg()
