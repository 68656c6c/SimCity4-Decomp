// cSC4Watercraft::DoFollowingTick: a boat that is towed turns towards the stern of the boat that tows it and is pulled along behind it.
#include <math.h>
#include "cISTETerrain.h"
#include "cS3DMatrix3.h"
#include "cSC4Watercraft.h"
#pragma intrinsic(sqrt, sin, cos, acos)

// codegen-only: __forceinline on three members of cS3DMatrix3, as in 0055E550, where the plain forms were
// tested and stay calls; the binary expands all of them here

extern const float DAT_00b0a18c;    // 1.0f
extern const float DAT_00b0a15c;    // 10.0f
extern float DAT_00b22a80;          // fill value of an unset vector component

// same members as in the integrated 00546F30 and 0062D450
__forceinline float Length(const cS3DVector3 &vector)
{ return (float)sqrt(vector.LengthSquared()); }

__forceinline void Normalize(cS3DVector3 &vector)
{ float scale = DAT_00b0a18c / Length(vector); vector.x *= scale; vector.y *= scale; vector.z *= scale; }

// the binary stores the value in a slot of its own ([esp+0x14]) and tests its bits
inline bool IsNaN(const float &value)
{
	union { float number; unsigned int bits; } copy;
	copy.number = value;
	return (copy.bits & 0x7f800000) == 0x7f800000 && (copy.bits & 0x7fffff) != 0;
}
inline float Clamp(float value, float low, float high)
{
	if (value < low)
		return low;
	if (value > high)
		return high;
	return value;
}

extern cISTETerrain *DAT_00b43cf4;

#pragma code_seg(".text$00567A50")
cS3DVector3 cSC4Watercraft::GetSternPosition()
{
	return currentPosition - currentDirection * GetRadius();
}
#pragma code_seg()

#pragma code_seg(".text$005694B0")
bool cSC4Watercraft::DoFollowingTick(float elapsed)
{
	if (!towingBoat)
		return false;
	position.y = DAT_00b43cf4->GetSeaLevel();
	float distance = GetRadius() + DAT_00b0a15c;
	cS3DVector3 target = towingBoat->GetSternPosition();
	target.y = DAT_00b43cf4->GetSeaLevel();
	cS3DVector3 towardBoat = towingBoat->GetSternPosition() - position;
	towardBoat[1] = 0.0f;
	Normalize(towardBoat);
	float maximumTurn = elapsed * guidedTurnRate;
	Normalize(direction);
	Normalize(towardBoat);
	float angle = acosf(towardBoat.Dot(direction)) * 57.29578f;
	if (IsNaN(angle))
		angle = 0.0f;
	cS3DVector3 pull = target - GetBowPosition();
	float pullLength = Length(pull);
	if (angle < 1.0f && pullLength < 1.0f)
		return true;
	distance = pullLength - distance;
	angle = Clamp(angle, 0.0f, maximumTurn);
	angle *= direction.Cross(towardBoat).y < 0.0f ? -1.0f : 1.0f;
	if (distance > 0.0f)
	{
		Normalize(pull);
		pull *= distance;
		position += pull;
		cS3DMatrix3 rotation(DAT_00b22a80);
		rotation.SetIdentity();
		rotation.RotateY(angle * 0.017453292f);
		direction = rotation * direction;
		MoveTo(&position, &direction);
		previousPosition = currentPosition;
		currentPosition = position;
		previousDirection = currentDirection;
		currentDirection = direction;
	}
	return true;
}
#pragma code_seg()
