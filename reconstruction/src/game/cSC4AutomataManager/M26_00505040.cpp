#include "cSC4EmergencyVehicle.h"

extern bool DAT_00b21b94;

#pragma code_seg(".text$00505040")
void cSC4EmergencyVehicle::SetCallNumber(uint16_t value)
{
	callNumber = value;
}

#pragma code_seg(".text$00505110")
void cSC4Vehicle::SetPathPos(const cS3DVector3 &newPosition)
{
	pathPosition = newPosition;
}

#pragma code_seg(".text$00505140")
void cSC4Vehicle::SetPrevOrient(const cS3DVector3 &orientation)
{
	previousOrientation = orientation;
}

#pragma code_seg(".text$00505400")
bool IsCameraFollowUpdating_00505400()
{
	return DAT_00b21b94;
}

#pragma code_seg(".text$00505520")
void cSC4Automaton::GetPosition(cS3DVector3 &target)
{
	target = position;
}

#pragma code_seg(".text$00505560")
void cSC4Automaton::SetDestination(const cS3DVector3 &newDestination)
{
	destination = newDestination;
}

#pragma code_seg(".text$00505580")
void cSC4Automaton::GetBoundingBox(cS3DVector3 *minCorner, cS3DVector3 *maxCorner)
{
	*minCorner = bounds.min;
	*maxCorner = bounds.max;
}
#pragma code_seg()
