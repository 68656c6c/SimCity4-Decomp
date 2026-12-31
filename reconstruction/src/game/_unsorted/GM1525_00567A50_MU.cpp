// cSC4Watercraft::DoFollowingTick: a boat that is towed turns towards the stern of its leader and is pulled along behind it.
#include <math.h>
#include "cISTETerrain.h"
#include "cS3DMatrix3.h"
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

class cSC4Watercraft
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void MoveTo(const cS3DVector3 *position, const cS3DVector3 *direction);   // +0x40
	virtual float GetRadius();                                                             // +0x44

	cS3DVector3 GetSternPosition();     // 0x00567A50
	cS3DVector3 GetBowPosition();       // 0x00567AB0: lastPosition + lastDirection * GetRadius()
	bool DoFollowingTick(float elapsed);

	char pad_0x004[0x40 - 4];
	cS3DVector3 position;               // +0x40
	char pad_0x04c[0x58 - 0x4c];
	cS3DVector3 direction;              // +0x58
	char pad_0x064[0x284 - 0x64];
	cSC4Watercraft *leader;             // +0x284
	char pad_0x288[0x2e8 - 0x288];
	cS3DVector3 previousPosition;       // +0x2e8
	cS3DVector3 lastPosition;           // +0x2f4
	cS3DVector3 previousDirection;      // +0x300
	cS3DVector3 lastDirection;          // +0x30c
	char pad_0x318[0x3dc - 0x318];
	float turnSpeed;                    // +0x3dc, degrees per time unit
};

#pragma code_seg(".text$00567A50")
cS3DVector3 cSC4Watercraft::GetSternPosition()
{
	return lastPosition - lastDirection * GetRadius();
}
#pragma code_seg()

#pragma code_seg(".text$005694B0")
bool cSC4Watercraft::DoFollowingTick(float elapsed)
{
	if (!leader)
		return false;
	position.y = DAT_00b43cf4->GetSeaLevel();
	float distance = GetRadius() + DAT_00b0a15c;
	cS3DVector3 target = leader->GetSternPosition();
	target.y = DAT_00b43cf4->GetSeaLevel();
	cS3DVector3 toLeader = leader->GetSternPosition() - position;
	toLeader[1] = 0.0f;
	Normalize(toLeader);
	float maximumTurn = elapsed * turnSpeed;
	Normalize(direction);
	Normalize(toLeader);
	float angle = acosf(toLeader.Dot(direction)) * 57.29578f;
	if (IsNaN(angle))
		angle = 0.0f;
	cS3DVector3 pull = target - GetBowPosition();
	float pullLength = Length(pull);
	if (angle < 1.0f && pullLength < 1.0f)
		return true;
	distance = pullLength - distance;
	angle = Clamp(angle, 0.0f, maximumTurn);
	angle *= direction.Cross(toLeader).y < 0.0f ? -1.0f : 1.0f;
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
		previousPosition = lastPosition;
		lastPosition = position;
		previousDirection = lastDirection;
		lastDirection = direction;
	}
	return true;
}
#pragma code_seg()
