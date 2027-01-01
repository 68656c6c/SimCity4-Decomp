#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$00604DD0")
uint8_t cSC4NetworkOccupant::GetFlip() const
{
	return rotationAndFlip >> 7;
}
#pragma code_seg()
