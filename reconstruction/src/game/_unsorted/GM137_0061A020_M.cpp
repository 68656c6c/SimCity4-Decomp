#include "cRZVariant.h"
#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$0061A020")
void cSC4NetworkOccupant::SetConnectionNodeEdgeTypes(uint32_t first, uint32_t second)
{
	uint32_t types[2];
	types[0] = first;
	types[1] = second;
	cRZVariant *value = new cRZVariant;
	if (value)
		value->AddRef();
	value->RefUint32(types, 2);
	AddProperty(0x4835c6a7, value, false);
	value->Release();
}
#pragma code_seg()
