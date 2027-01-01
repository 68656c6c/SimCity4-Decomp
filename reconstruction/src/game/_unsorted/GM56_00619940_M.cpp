#include "cSCProperty.h"
#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$00619940")
uint8_t cSC4NetworkOccupant::GetOneWayDirections()
{
	cISCProperty *property = GetProperty(0x4835c6aa);
	if (property)
		return GetValueToSet(property)->AsUint8();
	return 0;
}
#pragma code_seg()
