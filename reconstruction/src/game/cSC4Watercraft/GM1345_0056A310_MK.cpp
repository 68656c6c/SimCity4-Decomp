#include "cS3DTransform.h"
#include "cSC4Watercraft.h"

// Back to the position before the last movement.
#pragma code_seg(".text$0056A310")
void cSC4Watercraft::Crash_RegressToPreviousLocation()
{
	currentPosition = previousPosition;
	cS3DTransform transform;
	GetTransform(transform);
	transform.SetPosition(currentPosition);
	SetTransform(transform);
	position = currentPosition;
	FinishMove(true, true);
	UpdateEffects();
	UpdateLighting();
}
#pragma code_seg()
