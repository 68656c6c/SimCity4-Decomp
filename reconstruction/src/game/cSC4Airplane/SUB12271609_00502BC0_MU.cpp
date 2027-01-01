#include <algorithm>
#include <math.h>
#include "cISC4EffectsManager.h"
#include "cISTETerrain.h"
#include "cSC4Airplane.h"
#pragma intrinsic(sqrt)

extern const float kOne_00502BC0;                 // 0x00B098F4, 1.0f
__forceinline float Length(const cS3DVector3 &vector)
{ return (float)sqrt(vector.LengthSquared()); }

__forceinline cS3DVector3 Normalized(const cS3DVector3 &vector)
{ float scale = kOne_00502BC0 / Length(vector); return cS3DVector3(vector.x * scale, vector.y * scale, vector.z * scale); }

__forceinline void Normalize(cS3DVector3 &vector)
{
	float scale = kOne_00502BC0 / Length(vector);
	vector.x *= scale;
	vector.y *= scale;
	vector.z *= scale;
}

inline float Dot_00502BC0(const cS3DVector3 &a, const cS3DVector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
extern const cS3DVector3 kUpVector_00502BC0;      // 0x00B0991C

extern cISTETerrain *gTerrain_00502BC0;           // 0x00B43CF4
extern cISC4EffectsManager *gEffectsManager_00502BC0;   // 0x00B43D1C

#pragma code_seg(".text$00502BC0")
bool cSC4Airplane::AI_GotoDestination(const cS3DVector3 &goal, float elapsed)
{
	if (airplaneState < kStateFlying)
	{
		AI_TakeOff(elapsed);
		return false;
	}
	// The difference is written out by component here and with operator- for heading. The class uses both forms: the
	// matched DetectCollisions (0x00501C30) differs in 29 rows with operator- in place of its written out difference, the
	// matched AI_Taxi (0x00500980) needs operator-. With operator- here two products of Cross() load their factors
	// in the other order (8 rows).
	cS3DVector3 course(goal.x - startPoint.x, goal.y - startPoint.y, goal.z - startPoint.z);
	// the length is stored (fst) and the scale is computed apart from it, so Normalize() does not return it
	float courseLength = Length(course);
	Normalize(course);
	cS3DVector3 heading = goal - position;
	float distance = Length(heading);
	Normalize(heading);
	if (distance < 640.0f && Dot_00502BC0(heading, course) < -0.5f)
	{
		startPoint = position;
		turnPhase = 0;
	}
	bool onCourse = false;
	if (courseLength < 640.0f)
	{
		cS3DVector3 side = Normalized(course.Cross(kUpVector_00502BC0));
		cS3DVector3 turnPoint = side * 640.0f + startPoint;
		ClipToWorld(turnPoint);
		if (approachCorner == 0)
		{
			if (AI_TurnToVector(turnPoint - startPoint, elapsed))
			{
				++approachCorner;
				turnPhase = 0;
			}
		}
		else
		{
			onCourse = AI_FollowVectorAndTurn(turnPoint - position, turnPoint, goal - turnPoint, elapsed);
			if (turnPhase == 2 && Dot_00502BC0(heading, direction) < -0.5f)
			{
				startPoint = position;
				approachCorner = 0;
				turnPhase = 0;
			}
		}
	}
	else
		onCourse = AI_TurnToVector(goal - position, elapsed);

	float altitude = goal.y;
	cISTETerrain *terrain = gTerrain_00502BC0;      // read before the other object's call and kept in ebp across it
	float lowest = std::max(terrain->MaxHeight(), gEffectsManager_00502BC0->GetTallestBuildingAltitude());
	if (altitude < lowest)
	{
		altitude += distance * descentSlope;
		if (altitude > lowest)
			altitude = lowest;
	}
	AI_ApproachAltitude(altitude, false, elapsed);
	float speed = Length(velocity);
	float height = position.y - GetAltitude(goal);
	if (onCourse && (float)sqrt(height) * speed * 0.15f > distance)
		return true;
	return false;
}
#pragma code_seg()
