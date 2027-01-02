#include "cSC4Watercraft.h"

#pragma code_seg(".text$00567D80")
void cSC4Watercraft::MoveTo(const cS3DVector3 *newPosition, const cS3DVector3 *newDirection)
{
	if (newPosition)
		currentPosition = *newPosition;
	if (newDirection)
		currentDirection = *newDirection;
	cSC4Automaton::MoveTo(newPosition, newDirection);
	UpdateEffects();
	UpdateLighting();
}
#pragma code_seg()
