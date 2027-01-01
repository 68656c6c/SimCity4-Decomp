// flags: o1
#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$00604DC0")
uint8_t cSC4NetworkOccupant::GetRotation() const
{
	return rotationAndFlip & 0x7f;
}
#pragma code_seg()
