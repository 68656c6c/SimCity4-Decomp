#include "cS3DTransform.h"
#include "cSC4Watercraft.h"
#pragma intrinsic(sqrt)

__forceinline void Normalize(cS3DVector3 &vector)
{
	float scale = 1.0f / vector.Length();
	vector.x *= scale;
	vector.y *= scale;
	vector.z *= scale;
}
__forceinline float Clamp(float value, float low, float high)
{
	if (value < low)
		return low;
	if (value > high)
		return high;
	return value;
}

#pragma code_seg(".text$0056C430")
void cSC4Watercraft::Movement_PositionNew(const float &elapsed)
{
	cS3DTransform transform;
	GetTransform(transform);
	cS3DVector3 newPosition;
	newPosition = currentPosition;
	float newSteering = Clamp(steering, minSteering, maxSteering);
	steering = newSteering;
	float newSpeed = Clamp(speed, minSpeed, maxSpeed);
	speed = newSpeed;
	if (newSteering != 0.0f) {
		if (newSpeed != 0.0f) {
			cS3DTransform turn;
			Movement_PositionTurning(elapsed, transform, newPosition, turn);
			previousDirection = currentDirection;
			cS3DVector3 newDirection;
			// written out: cS3DMatrix3::operator*() adds the products in another order
			newDirection.x = turn.rotation.rows[0].x * currentDirection.x + (turn.rotation.rows[0].y * currentDirection.y + turn.rotation.rows[0].z * currentDirection.z);
			newDirection.y = turn.rotation.rows[1].x * currentDirection.x + (turn.rotation.rows[1].y * currentDirection.y + turn.rotation.rows[1].z * currentDirection.z);
			newDirection.z = turn.rotation.rows[2].x * currentDirection.x + (turn.rotation.rows[2].y * currentDirection.y + turn.rotation.rows[2].z * currentDirection.z);
			currentDirection = newDirection;
			Normalize(currentDirection);
			goto moved;
		}
	}
	else {
		if (newSpeed != 0.0f) {
			Movement_PositionStraight(elapsed, transform, newPosition);
			goto moved;
		}
	}
	FindState(0x10);
moved:
	previousPosition = currentPosition;
	currentPosition = newPosition;
	if (speed != 0.0f || steering != 0.0f)
		Movement_Rotation(transform);
	SetTransform(transform);
	position = currentPosition;
	direction = currentDirection;
	FinishMove(true, true);
	UpdateEffects();
	UpdateLighting();
}
#pragma code_seg()
