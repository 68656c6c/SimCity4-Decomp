#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$00619890")
bool cSC4NetworkOccupant::IsLit() const
{
	return (networkFlags >> 29) & 1;
}
#pragma code_seg()
