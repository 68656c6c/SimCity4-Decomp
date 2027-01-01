#include "cRZVariant.h"
#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$0061B9A0")
void cSC4NetworkOccupant::SetPassageCeiling(float height)
{
	cRZAutoRefCount<cRZVariant> value(new cRZVariant(height));
	AddProperty(0x4835c6a8, value, false);
}
#pragma code_seg()
