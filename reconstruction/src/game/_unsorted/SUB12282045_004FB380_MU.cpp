// One tick of a vehicle that the player drives: turns the heading by the angle of the mover, moves ahead by the current value of the
// speed tween and stores the speed that results from the distance covered (class and member names inferred).
#include <math.h>
#include "cS3DTransform.h"
#pragma intrinsic(sqrt, sin, cos)
struct cVehicleMover_004FB380
{
	char pad_0x00[0x5c];
	float turnAngle;                 // +0x5c
};
struct cSpeedTween_004FB380
{
	char pad_0x00[0x10];
	float GetCurrent();              // 0x004FA960
};
class cDrivenVehicle_004FB380
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void SetPositionAndDirection(const cS3DVector3 &position, const cS3DVector3 &direction);   // +0x40
	virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
	virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
	virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
	virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9c();
	virtual void vfn_0xa0(); virtual void vfn_0xa4(); virtual void vfn_0xa8(); virtual void vfn_0xac();
	virtual void vfn_0xb0(); virtual void vfn_0xb4(); virtual void vfn_0xb8(); virtual void vfn_0xbc();
	virtual void vfn_0xc0(); virtual void vfn_0xc4(); virtual void vfn_0xc8(); virtual void vfn_0xcc();
	virtual void vfn_0xd0(); virtual void vfn_0xd4(); virtual void vfn_0xd8(); virtual void vfn_0xdc();
	virtual cVehicleMover_004FB380 *GetMover();                                        // +0xe0
	bool DoPlayerDriveTick(float dt);                                         // 0x00508C50
	bool Tick(float dt);

	char pad_0x04[0x40 - 0x04];
	cS3DVector3 position;            // +0x40
	char pad_0x4c[0x58 - 0x4c];
	cS3DVector3 direction;           // +0x58
	char pad_0x64[0x94 - 0x64];
	float speed;                     // +0x94
	char pad_0x98[0x1a0 - 0x98];
	cSpeedTween_004FB380 speedTween;          // +0x1a0
};
#pragma code_seg(".text$004FB380")
bool cDrivenVehicle_004FB380::Tick(float dt)
{
	cS3DVector3 oldPosition(position);
	bool moved = DoPlayerDriveTick(dt);
	if (moved)
	{
		cVehicleMover_004FB380 *mover = GetMover();
		cS3DVector3 newDirection(direction);
		cS3DTransform transform;
		transform.RotateY(mover->turnAngle);
		transform.TransformVector(newDirection);
		direction = newDirection;
		float distance = speedTween.GetCurrent() * dt;
		cS3DVector3 newPosition(position + direction * distance);
		SetPositionAndDirection(newPosition, newDirection);
	}
	speed = (position - oldPosition).Length() / dt;
	return moved;
}
#pragma code_seg()
