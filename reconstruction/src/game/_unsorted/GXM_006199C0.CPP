#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$006199C0")
bool cSC4NetworkOccupant::IsSupportPylonPresent() const
{
	return (networkFlags >> 30) & 1;
}
#pragma code_seg()
