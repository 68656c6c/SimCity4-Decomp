// One tick of an aircraft that the player drives: turns the heading by the angle of the state, moves ahead by the current speed
// and stores the speed that results from the distance covered.
#include <math.h>
#include "cS3DTransform.h"
#include "cSC4Aircraft.h"
#pragma intrinsic(sqrt, sin, cos)

#pragma code_seg(".text$004FB380")
bool cSC4Aircraft::DoPlayerDriveTick(float elapsed)
{
	cS3DVector3 oldPosition(position);
	bool moved = cSC4Automaton::DoPlayerDriveTick(elapsed);
	if (moved)
	{
		tAutomataStatePlayerDrive *drive = static_cast<tAutomataStatePlayerDrive *>(GetState());
		cS3DVector3 newDirection(direction);
		cS3DTransform transform;
		transform.RotateY(drive->field_0x5c);   // turn angle of this tick
		transform.TransformVector(newDirection);
		direction = newDirection;
		float distance = speed.GetCurrent() * elapsed;
		cS3DVector3 newPosition(position + direction * distance);
		MoveTo(&newPosition, &newDirection);
	}
	actualSpeed = (position - oldPosition).Length() / elapsed;
	return moved;
}
#pragma code_seg()
