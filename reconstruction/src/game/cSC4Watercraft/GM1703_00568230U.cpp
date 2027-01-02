#include "cS3DTransform.h"
#include "cSC4Watercraft.h"

#pragma intrinsic(sqrt)
extern const float DAT_00b0a18c_00568230;   // 1.0f

__forceinline void Normalize(cS3DVector3 &vector)
{
	float scale = DAT_00b0a18c_00568230 / vector.Length();
	vector.x *= scale;
	vector.y *= scale;
	vector.z *= scale;
}

#pragma code_seg(".text$00568230")
void cSC4Watercraft::Movement_PositionStraight(float elapsed, cS3DTransform &transform, cS3DVector3 &newPosition)
{
	cS3DVector3 heading(currentDirection.x, 0.0f, currentDirection.z);
	Normalize(heading);
	float distance = distanceFactor * speed * elapsed;
	newPosition = heading * distance + currentPosition;
	transform.SetPosition(newPosition);
}
#pragma code_seg()
