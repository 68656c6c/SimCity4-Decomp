// cSC4ConstructionOccupant_005CBE10: turns the second model (+0x104) about the vertical axis
#include <math.h>
#include "cS3DTransform.h"
#include "cS3DVector3.h"
#pragma intrinsic(sin, cos, sqrt)

// 0xB0A7F8, only read here; a plain 1.0f would be folded, the binary divides by loading it from .data
static float gUnitLength = 1.0f;

// (SetColumn_005CBE10, SetIdentity as in the constructor 0x5997B0)
__forceinline void SetRotation_005CBE10(cS3DMatrix3 &self, const cS3DVector3 &q, float w)
{
		float yy = 2.0f * (q.y * q.y);
		float xx = 2.0f * (q.x * q.x);
		float zz = 2.0f * (q.z * q.z);
		self.rows[2].z = 1.0f - xx - yy;
		self.rows[1].y = 1.0f - xx - zz;
		self.rows[0].x = 1.0f - yy - zz;
		float xz = 2.0f * (q.z * q.x);
		float xy = 2.0f * (q.y * q.x);
		float xw = 2.0f * (q.x * w);
		float yz = 2.0f * (q.z * q.y);
		float yw = 2.0f * (q.y * w);
		float zw = 2.0f * (q.z * w);
		self.rows[0].y = xy + zw;
		self.rows[0].z = xz - yw;
		self.rows[1].x = xy - zw;
		self.rows[1].z = yz + xw;
		self.rows[2].x = yw + xz;
		self.rows[2].y = yz - xw;
	}

__forceinline void SetAxisAngle(cS3DMatrix3 &self, const cS3DVector3 &axis, float halfAngle)
{
		cS3DVector3 q(axis);
		float length = (float)sqrt(axis.x * axis.x + axis.y * axis.y + axis.z * axis.z);
		q *= gUnitLength / length;
		q *= (float)sin(halfAngle);
		SetRotation_005CBE10(self, q, (float)cos(halfAngle));
	}

__forceinline void SetRotationChanged(cS3DTransform &self)
{ self.changeFlags |= cS3DTransform::kRotated; ++self.changeCount; }

class cS3DModelInstance_005CBE10
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void GetTransform(cS3DTransform *transform);        // +0x24
	virtual void SetTransform(const cS3DTransform *transform);  // +0x28
};
class cSC4ConstructionOccupant_005CBE10
{
public:
	void SetCraneYaw(float yaw);

private:
	char pad_0x000[0x104];
	cS3DModelInstance_005CBE10 *mCraneTop;                               // +0x104
};

#pragma code_seg(".text$005CBE10")
void cSC4ConstructionOccupant_005CBE10::SetCraneYaw(float yaw)
{
	yaw += 3.1415927f;
	while (yaw > 6.2831855f)
		yaw -= 6.2831855f;
	cS3DTransform transform;
	mCraneTop->GetTransform(&transform);
	SetAxisAngle(transform.rotation, cS3DVector3(0.0f, 1.0f, 0.0f), yaw * -0.5f);
	SetRotationChanged(transform);
	mCraneTop->SetTransform(&transform);
}
#pragma code_seg()
