// 004FFAE0: flies the aircraft in steps of 0.1 until its vertical speed is steady, and returns the slope of the path
// (climb over forward speed). Twin of 004FF840.
#include <math.h>
#pragma intrinsic(sin, cos, sqrt, fabs, acos)
#include "cS3DTransform.h"
#include "cSC4Airplane.h"

extern const float DAT_00b098f4_004FFAE0;    // 1.0f

inline float LengthSquared(const cS3DVector3 &v) { return v.x * v.x + (v.y * v.y + v.z * v.z); }
inline void SetLength(cS3DVector3 &v, float length)
{
	float lengthSquared = LengthSquared(v);
	if (lengthSquared > 0.0f)
	{
		float scale = length / (float)sqrt(lengthSquared);
		v.x *= scale;
		v.y *= scale;
		v.z *= scale;
	}
}

#pragma code_seg(".text$004FFAE0")
float cSC4Airplane::CalculateDescentSlope()
{
	float angle = maxPitch;
	cS3DVector3 newHeading(0.0f, (float)sin(angle), (float)cos(angle));
	Controls input;
	input.pitch = -1.0f;
	input.roll = 0.0f;
	input.yaw = 0.0f;
	input.throttle = approachThrottle;
	input.flaps = 1.0f;
	input.trim = 0.0f;
	bool done = false;
	int stepsLeft = 100;
	cS3DVector3 flightVelocity = newHeading * takeoffSpeed;
	do
	{
		if (--stepsLeft < 0)
			break;
		cS3DVector3 force = CalculateForces(flightVelocity, newHeading, input);
		cS3DVector3 acceleration = force * (DAT_00b098f4_004FFAE0 / mass);
		cS3DVector3 newVelocity = acceleration * 0.1f + flightVelocity;
		float newSpeed = (float)sqrt(LengthSquared(newVelocity));
		if (newSpeed < 0.0001f)
			SetLength(newVelocity, 0.0f);
		else if (newSpeed > maxSpeed)
			SetLength(newVelocity, maxSpeed);
		if (fabs(newVelocity.y - flightVelocity.y) < 0.05f)
			done = true;
		cS3DTransform transform;
		UpdateOrientation(flightVelocity, newHeading, input, transform, 0.1f);
		flightVelocity = newVelocity;
	} while (!done);
	return (float)fabs(flightVelocity.y / flightVelocity.z);
}
#pragma code_seg()
