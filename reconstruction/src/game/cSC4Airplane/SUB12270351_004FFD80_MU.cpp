// 004FFD80: flies the aircraft in steps of 0.1 until its heading turns at a constant rate, and returns that rate in
// radians per second (ten times the angle turned per step). Twin of 004FF840.
#include <math.h>
#pragma intrinsic(sin, cos, sqrt, fabs, acos)
#include "cS3DTransform.h"
#include "cSC4Airplane.h"

extern const float DAT_00b098f4_004FFD80;    // 1.0f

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

#pragma code_seg(".text$004FFD80")
float cSC4Airplane::CalculateTurnRate()
{
	float angle = maxPitch;
	cS3DVector3 newHeading(0.0f, (float)sin(angle), (float)cos(angle));
	Controls input;
	input.pitch = approachPitch;
	input.roll = 1.0f;
	input.yaw = 1.0f;
	input.throttle = approachThrottle;
	input.flaps = 1.0f;
	input.trim = 0.0f;
	bool done = false;
	int stepsLeft = 100;
	cS3DVector3 flightVelocity = newHeading * takeoffSpeed;
	float rate = 0.0f;
	do
	{
		if (--stepsLeft < 0)
			break;
		cS3DVector3 force = CalculateForces(flightVelocity, newHeading, input);
		cS3DVector3 acceleration = force * (DAT_00b098f4_004FFD80 / mass);
		cS3DVector3 newVelocity = acceleration * 0.1f + flightVelocity;
		float newSpeed = (float)sqrt(LengthSquared(newVelocity));
		if (newSpeed < 0.0001f)
			SetLength(newVelocity, 0.0f);
		else if (newSpeed > maxSpeed)
			SetLength(newVelocity, maxSpeed);
		cS3DVector3 oldHeading = newHeading;
		cS3DTransform transform;
		UpdateOrientation(flightVelocity, newHeading, input, transform, 0.1f);
		float dot = oldHeading.Dot(newHeading);
		float cosine;
		if (dot < -1.0f)
			cosine = -1.0f;
		else if (dot > 1.0f)
			cosine = 1.0f;
		else
			cosine = dot;
		float newTurnRate = (float)acos(cosine) * 10.0f;
		if (fabs(newTurnRate - rate) < 0.001f)
			done = true;
		rate = newTurnRate;
		flightVelocity = newVelocity;
	} while (!done);
	return rate;
}
#pragma code_seg()
