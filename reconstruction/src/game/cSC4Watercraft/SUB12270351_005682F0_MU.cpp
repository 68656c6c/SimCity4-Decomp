// Rolls the boat: turns the transform around its direction, by an angle that follows speed and steering.
#include <math.h>
#include "cS3DTransform.h"
#include "cSC4Watercraft.h"
#pragma intrinsic(sqrt, sin, cos)

extern const float g_one_b0a18c_005682F0;     // 0x00B0A18C (1.0f)

inline float Length(float x, float y, float z) { return (float)sqrt(x * x + (y * y + z * z)); }
// codegen-only: __forceinline (left as a call by cl without it)
__forceinline void SetRotation(cS3DMatrix3 &matrix, const cS3DVector3 &q, float w)
{
	float yy = q.y * q.y + q.y * q.y;
	float xx = q.x * q.x + q.x * q.x;
	float zz = q.z * q.z + q.z * q.z;
	matrix.rows[2].z = 1.0f - xx - yy;
	matrix.rows[1].y = 1.0f - xx - zz;
	matrix.rows[0].x = 1.0f - yy - zz;
	float xz = q.z * q.x + q.z * q.x;
	float xy = q.y * q.x + q.y * q.x;
	float xw = q.x * w + q.x * w;
	float yz = q.z * q.y + q.z * q.y;
	float yw = q.y * w + q.y * w;
	float zw = q.z * w + q.z * w;
	matrix.rows[0].y = xy + zw;
	matrix.rows[0].z = xz - yw;
	matrix.rows[1].x = xy - zw;
	matrix.rows[1].z = yz + xw;
	matrix.rows[2].x = yw + xz;
	matrix.rows[2].y = yz - xw;
}
// codegen-only: __forceinline (left as a call by cl without it)
__forceinline void SetAxisAngle(cS3DMatrix3 &matrix, const cS3DVector3 &axis, float angle)
{
	angle *= 0.5f;
	cS3DVector3 q(axis);
	q *= g_one_b0a18c_005682F0 / Length(axis.x, axis.y, axis.z);
	q *= (float)sin(angle);
	SetRotation(matrix, q, (float)cos(angle));
}

#pragma code_seg(".text$005682F0")
void cSC4Watercraft::Movement_Pitch(cS3DTransform &transform)
{
	if (speed > 0.0f)
	{
		float ratio = speed / maxSpeed;
		float angle = ratio * rollPerSteering * steering;
		float high = maxRoll;
		float low = -maxRoll;
		if (angle < low)
			angle = low;
		else if (angle > high)
			angle = high;
		SetAxisAngle(transform.rotation, currentDirection, angle);
		transform.changeFlags |= cS3DTransform::kRotated;
		++transform.changeCount;
	}
}
#pragma code_seg()
