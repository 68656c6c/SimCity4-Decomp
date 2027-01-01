#include <vector>
#include "cISC4AEMSEvents.h"
#include "cISC4City.h"
#include "cISC4LotManager.h"
#include "cISTETerrain.h"
#include "cS3DTransform.h"
#include "cSC4Airplane.h"
#pragma intrinsic(sqrt, fabs)
#pragma function(acos)
extern const float DAT_00b098f4;                      // 1.0f
extern const float DAT_00b09928;                      // the steepest slope to roll over, pi / 8
inline float LengthSquared(float x, float y, float z) { return x * x + y * y + z * z; }
// By the function above, other bytes with the members LengthSquared and Length of the header.
inline float LengthSquared(const cS3DVector3 &vector)
{
	return ::LengthSquared(vector.x, vector.y, vector.z);
}

// the original expands it, cl calls the plain function
__forceinline float Length(const cS3DVector3 &vector)
{
	return (float)sqrt(LengthSquared(vector));
}

// codegen-only: __forceinline because cl calls the plain function; the original expands it at all of them
__forceinline void SetLength(cS3DVector3 &vector, float length)
{
	float squared = LengthSquared(vector);
	if (squared > 0.0f)
		vector *= length / (float)sqrt(squared);
}
inline float Dot(const cS3DVector3 &a, const cS3DVector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float Clamp(float value, float low, float high) { return value < low ? low : (value > high ? high : value); }
class cISC4AutomataManager                                          // the object of city slot +0xb4
{
public:
	void GetRunwayPoints(const cS3DVector3 &position, std::vector<cS3DVector3> *points);   // 0x004FC7B0
};
extern cISTETerrain *DAT_00b43cf4;
extern cISC4City *DAT_00b43cec;
extern cISC4LotManager *DAT_00b43d08;
cISC4AEMSEvents *FUN_00602640();
// The binary shows an expanded by-value function here: the force has a slot that it shares with
// the locals of later blocks, and the sum is built directly in the caller's variable.
// codegen-only: __forceinline because cl calls the plain function
__forceinline cS3DVector3 GetNextVelocity(const cSC4Airplane &airplane, float elapsed)
{
	cS3DVector3 force = airplane.CalculateForces(airplane.velocity, airplane.direction, airplane.controls);
	return force * (DAT_00b098f4 / airplane.mass) * elapsed + airplane.velocity;
}

// 0x004FCEF0: the binary expands this body in UpdatePhysics where the state is known and calls it elsewhere.
#pragma code_seg(".text$004FCEF0")
void cSC4Airplane::SetAirplaneState(State newState)
{
	if (airplaneState != newState)
	{
		switch (newState)
		{
		case kStateOnGround:
			dropsLeft = 3;
			if (airplaneState == kStateStopped && isPlayerDriven)
				FUN_00602640()->StartSound(9);
			if (airplaneState == kStateFlying && isPlayerDriven)
			{
				cISC4AEMSEvents *sounds = FUN_00602640();
				sounds->EndSound(13);
				sounds->StartSound(13);
			}
			break;
		case kStateStopped:
			if (isPlayerDriven)
			{
				cISC4AEMSEvents *sounds = FUN_00602640();
				sounds->EndSound(9);
				sounds->EndSound(8);
				sounds->EndSound(10);
				sounds->StartSound(10);
			}
			break;
		}
		airplaneState = newState;
	}
}
#pragma code_seg()
#pragma code_seg(".text$00503CB0")
void cSC4Airplane::UpdatePhysics(float elapsed)
{
	float speed = Length(velocity);
	if (speed < 0.0001f)
		SetLength(velocity, 0.0f);
	else if (speed > maxSpeed)
		SetLength(velocity, maxSpeed);

	cS3DVector3 newVelocity = GetNextVelocity(*this, elapsed);
	cISTETerrain *terrain = DAT_00b43cf4;
	cS3DVector3 newPosition = (newVelocity + velocity) * (elapsed * 0.5f) + position;
	bool inBounds = terrain->LocationIsInBounds(newPosition.x, newPosition.z);
	float altitude = GetAltitude(newPosition);
	float flightAltitude = (isPlayerDriven ? 30.0f : 10.0f) + altitude;

	bool onRunway = false;
	if (inBounds)
	{
		cISC4AutomataManager *runways = DAT_00b43cec->GetAircraftManager();
		std::vector<cS3DVector3> points;
		runways->GetRunwayPoints(position, &points);
		if (!points.empty())
			onRunway = true;
		else
		{
			runways->GetRunwayPoints(newVelocity + position, &points);
			onRunway = !points.empty();
		}
	}
	if (airplaneState == kStateStopped && (controls.throttle > 0.0001f || (float)fabs(controls.yaw) > 0.0001f))
		SetAirplaneState(kStateOnGround);
	if (airplaneState == kStateFlying && !onRunway && newPosition.y < flightAltitude)
	{
		newPosition.y = flightAltitude;
		if (newVelocity.y < 0.0f)
			newVelocity.y = 0.0f;
	}
	if (airplaneState == kStateTakingOff && newPosition.y > flightAltitude)
		SetAirplaneState(kStateFlying);

	if (airplaneState <= kStateOnGround)
	{
		newPosition.y = altitude;
		bool blocked = false;
		if (!onRunway)
			blocked = DAT_00b43d08->GetLot(newPosition) != 0;
		bool inWater = false;
		if (inBounds)
		{
			int cellX, cellZ;
			DAT_00b43cec->PositionToCell(newPosition.x, newPosition.z, cellX, cellZ);
			inWater = terrain->CellHasWater(cellX, cellZ);
		}
		float angle = 0.0f;
		if (!onRunway)
		{
			cS3DVector3 heading = newPosition - position;
			float length = Length(heading);
			if (length < 0.1f)
				heading = direction;
			else
				heading *= DAT_00b098f4 / length;
			cS3DVector3 level(heading[0], 0.0f, heading[2]);
			float levelLength = Length(level);
			if (levelLength > 0.0001f)
				level *= DAT_00b098f4 / levelLength;
			angle = (float)acos(Clamp(level.Dot(heading), -1.0f, 1.0f));
			if (heading[1] < 0.0f)
				angle = -angle;
		}
		if (!blocked && inBounds && !inWater && !(angle > DAT_00b09928))
		{
			if (speed > takeoffSpeed && newVelocity.y > 0.0f)
				SetAirplaneState(kStateTakingOff);
			else if (speed < takeoffSpeed)
			{
				newVelocity.y = 0.0f;
				pitch = angle;
			}
		}
		else
		{
			newPosition = position;
			SetLength(newVelocity, 0.0f);
		}
	}
	else if (newPosition.y <= altitude)
	{
		newPosition.y = altitude;
		if (inBounds)
		{
			int cellX, cellZ;
			DAT_00b43cec->PositionToCell(newPosition.x, newPosition.z, cellX, cellZ);
			if (!terrain->CellHasWater(cellX, cellZ))
				SetAirplaneState(kStateOnGround);
		}
		else
			SetAirplaneState(kStateFlying);
	}
	position = newPosition;
	velocity = newVelocity;
	DetectCollisions();
	ClipToWorld(position);

	cS3DTransform transform;
	UpdateOrientation(velocity, direction, controls, transform, elapsed);
	if (airplaneState <= kStateOnGround)
	{
		velocity = direction * direction.Dot(velocity);
		if (airplaneState == kStateOnGround && (float)fabs(controls.throttle) < 0.0001f && (float)fabs(controls.yaw) < 0.0001f && Length(velocity) < 0.1f)
			SetAirplaneState(kStateStopped);
	}
	transform.SetPosition(position);
	SetTransform(transform);
}
#pragma code_seg()
