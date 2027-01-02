// cSC4Vehicle::DoPullOverTick: a vehicle leaves its lane and stops at the side of the road. After 1000 ms the state ends when the count of
// connections of the cell is above 3 or when the vehicle is not within the radius of the controller.
#include "cISC4City.h"
#include "cS3DMatrix3.h"
#include "cSC4Vehicle.h"

// codegen-only: __forceinline on SetLength and IsNaN_0055E550; each tested alone as a plain function, cl leaves a call, the binary expands both here

extern const float DAT_00b0a0e8_0055E550;    // 1.0f
extern float DAT_00b22978_0055E550;          // fill value of an unset vector component

__forceinline float Length(const cS3DVector3 &vector)
{ return (float)sqrt(vector.LengthSquared()); }

__forceinline void Normalize(cS3DVector3 &vector)
{ vector *= DAT_00b0a0e8_0055E550 / Length(vector); }

__forceinline void SetLength(cS3DVector3 &vector, float length)
{
	float square = vector.LengthSquared();
	if (square > 0.0f)
		vector *= length / (float)sqrt(square);
}

// the binary stores the value in a slot of its own ([esp+0xc]) and tests its bits
__forceinline bool IsNaN_0055E550(const float &value)
{
	union { float number; unsigned int bits; } copy;
	copy.number = value;
	return (copy.bits & 0x7f800000) == 0x7f800000 && (copy.bits & 0x7fffff) != 0;
}

class cISC4NetworkManager_0055E550
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual float GetAltitude(float x, float z);                            // +0x48
};
class cISC4TrafficSimulator_0055E550
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual int GetConnectionCount(int kind, int cellX, int cellZ);              // +0x64
};
extern cISC4NetworkManager_0055E550 *DAT_00b43d54_0055E550;
extern cISC4City *DAT_00b43cec_0055E550;
extern cISC4TrafficSimulator_0055E550 *DAT_00b43da8_0055E550;

#pragma code_seg(".text$0055E550")
bool cSC4Vehicle::DoPullOverTick(float elapsed)
{
	if (CheckAutomataFlag(1))
		return true;
	tAutomataStatePullOver *state = static_cast<tAutomataStatePullOver *>(GetState());
	if (state->time == 0.0f)
	{
		SetSpeed(0.25f * 0.01666667f, 1.0f);
		state->along = direction;
		Normalize(state->along);
		state->side = state->along;
		cS3DMatrix3 rotation;
		rotation.SetIdentity();
		rotation.RotateY(-1.5707964f);
		state->side = rotation * state->side;
		cISC4Occupant *other = state->controller->GetOccupant();
		if (other)
		{
			cS3DVector3 center(DAT_00b22978_0055E550);
			other->GetPosition(&center);
			if ((position - center).Dot(state->side) < 0.0f)
				state->side = -state->side;
		}
	}
	else
	{
		if (state->time < 1000.0f)
		{
			float step = GetCurrentSpeed() * elapsed;
			if (step > 0.0f)
			{
				cS3DVector3 sideStep = state->side;
				SetLength(sideStep, (radius * 1.5f) * elapsed * 0.001f);
				cS3DVector3 forwardStep = state->along;
				SetLength(forwardStep, step);
				cS3DVector3 newPosition = forwardStep + position + sideStep;
				newPosition.y = DAT_00b43d54_0055E550->GetAltitude(newPosition.x, newPosition.z);
				cS3DVector3 newDirection = newPosition - position;
				newDirection *= DAT_00b0a0e8_0055E550 / Length(newDirection);
				if (!IsNaN_0055E550(newDirection.y))
					direction = newDirection;
				position = newPosition;
				MoveTo(&newPosition, &newDirection);
			}
			// 0.0f, written as an integer like in the original
			reinterpret_cast<int &>(actualSpeed) = 0;
			state->time += elapsed;
			return true;
		}
		else
		{
			direction = state->along;
			MoveTo(0, &direction);
			int cellX = 0;
			int cellZ = 0;
			DAT_00b43cec_0055E550->PositionToCell(position.x, position.z, cellX, cellZ);
			if (DAT_00b43da8_0055E550->GetConnectionCount(1, cellX, cellZ) > 3)
				PopState();
			if (!state->controller->IsPointWithinRadius(&position.x, 0))
				PopState();
		}
	}
	state->time += elapsed;
	return true;
}
#pragma code_seg()
