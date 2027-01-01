#include "cISCProperty.h"
#include "cRZVariant.h"
#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$0061BA90")
void cSC4NetworkOccupant::SetComplexPieceOrigin(int32_t x, int32_t z)
{
	uint32_t origin = (z << 16) + x;
	cISCProperty *property = GetProperty(0x4835c6ab);
	if (property) {
		property->SetPropertyValue(cRZVariant(origin));
		return;
	}
	cRZAutoRefCount<cRZVariant> value(new cRZVariant(origin));
	AddProperty(0x4835c6ab, value, false);
}
#pragma code_seg()
