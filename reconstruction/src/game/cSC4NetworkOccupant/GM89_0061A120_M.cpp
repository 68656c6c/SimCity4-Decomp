#include "cRZVariant.h"
#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$0061A120")
void cSC4NetworkOccupant::SetRetrofitFlag(bool value)
{
	if (!value) {
		RemoveProperty(0x4835c6ac, false);
		return;
	}
	cRZAutoRefCount<cRZVariant> flag(new cRZVariant);
	AddProperty(0x4835c6ac, flag, false);
}
#pragma code_seg()
