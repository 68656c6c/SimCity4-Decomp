#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$00604D80")
bool cSC4NetworkOccupant::IsUsable() const
{
	return HasNetworkFlag(kUsable);
}
#pragma code_seg()
