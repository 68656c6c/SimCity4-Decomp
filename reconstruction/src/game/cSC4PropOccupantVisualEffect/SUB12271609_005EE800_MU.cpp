// cSC4PropOccupantVisualEffect_005EE800::UpdateVisualEffectTransform: hands the prop's position and orientation to its effect.
// The matched RestartEffect (0x005EE9C0) calls it after it has created the effect.
#include <math.h>
#pragma intrinsic(sin, cos)
#include "cS3DVector3.h"
#include "cISC4VisualEffect.h"
#include "cS3DTransform.h"

// Matrix and transform text as in 0x0064AD90 (SetRotation as in the matched 0x0061E8A0). The vector constructor fills from the start value
// here (load at 0x005EE811); in 0x0064AD90 and 0x0061E8A0 it leaves the fields unset.
extern const float DAT_00b231a0_005EE800;                      // start value of the vectors
// codegen-only: __forceinline on the two constructors and the two SetRotation members, as in the matched 0x0061E8A0; each
// was compiled as a plain member in this file, and the result is then not exact.
__forceinline void SetRotation(cS3DMatrix3 &matrix, float angleX, float angleY, float angleZ)
{
	float cosX = cosf(angleX);
	float sinX = sinf(angleX);
	float cosY = cosf(angleY);
	float sinY = sinf(angleY);
	float cosZ = cosf(angleZ);
	float sinZ = sinf(angleZ);
	float sinYcosX = sinY * cosX;
	float sinYsinX = sinY * sinX;
	matrix.rows[0].Set(cosZ * cosY, -(sinZ * cosY), sinY);
	matrix.rows[1].Set(sinYsinX * cosZ + sinZ * cosX, cosZ * cosX - sinYsinX * sinZ, -(cosY * sinX));
	matrix.rows[2].Set(sinZ * sinX - sinYcosX * cosZ, sinYcosX * sinZ + cosZ * sinX, cosY * cosX);
}

__forceinline void SetRotation(cS3DTransform &transform, float angleX, float angleY, float angleZ)
{
	SetRotation(transform.rotation, angleX, angleY, angleZ);
	transform.changeFlags |= cS3DTransform::kRotated;
	++transform.changeCount;
}

class cISC4PropOccupant_005EE800
{
public:
	virtual void vfn_0x00_005EE800(); virtual void vfn_0x04_005EE800(); virtual void vfn_0x08_005EE800(); virtual void vfn_0x0c_005EE800();
	virtual void vfn_0x10_005EE800(); virtual void vfn_0x14_005EE800(); virtual void vfn_0x18_005EE800(); virtual void vfn_0x1c_005EE800();
	virtual void vfn_0x20_005EE800();
	virtual int GetOrientation();                           // +0x24
};
class cISC4Occupant_005EE800
{
public:
	virtual void vfn_0x00_005EE800(); virtual void vfn_0x04_005EE800(); virtual void vfn_0x08_005EE800(); virtual void vfn_0x0c_005EE800();
	virtual void vfn_0x10_005EE800(); virtual void vfn_0x14_005EE800(); virtual void vfn_0x18_005EE800(); virtual void vfn_0x1c_005EE800();
	virtual void GetPosition(cS3DVector3 *position);        // +0x20
};

// TODO(layout): the interfaces are base classes; here they are members at the offsets of the class's vtables
class cSC4PropOccupantVisualEffect_005EE800
{
public:
	void UpdateVisualEffectTransform();

	char pad_0x00[4];
	cISC4PropOccupant_005EE800 propBase;                             // +0x04
	char pad_0x08[4];
	cISC4Occupant_005EE800 occupantBase;                             // +0x0c
	char pad_0x10[0x6c - 0x10];
	cISC4VisualEffect *effect;                              // +0x6c
};

#pragma code_seg(".text$005EE800")
void cSC4PropOccupantVisualEffect_005EE800::UpdateVisualEffectTransform()
{
	if (effect)
	{
		cS3DVector3 position(DAT_00b231a0_005EE800);
		occupantBase.GetPosition(&position);
		cS3DTransform transform;
		SetRotation(transform, 0.0f, -propBase.GetOrientation() * 1.5707964f, 0.0f);
		transform.SetPosition(position);
		effect->SetEffectTransform(transform);
	}
}
#pragma code_seg()
