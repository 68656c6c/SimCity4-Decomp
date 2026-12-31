// cSC4Flame_00470CA0: hands the flame's position and orientation to its visual effect. Called by the matched cSC4Flame_00470CA0::Update (0x004710D0).
#include <math.h>
#pragma intrinsic(sin, cos)
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cISC4VisualEffect.h"
#include "cS3DTransform.h"

// Vector, matrix and transform text as in the matched 0x005EE800. The vector constructor fills from the start value, as in the
// matched constructor of this class (0x00470BC0); here cl drops the stores.
extern const float DAT_00b21640_00470CA0;                      // start value of the vectors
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

class cSC4Flame_00470CA0
{
public:
	void UpdateEffectTransform();

private:
	bool field_0x00, field_0x01, field_0x02;                // as in 0x00470BC0
	unsigned int mOrientation;                              // +0x04
	cS3DVector3 mPosition;                                  // +0x08
	cS3DTransform mTransform;                               // +0x14
	cRZAutoRefCount<cISC4VisualEffect> mEffect;             // +0x4c, 0x004710D0 releases it and hands out its address like AsPPVoid
};

#pragma code_seg(".text$00470CA0")
// the name is ours, the binary does not give one
void cSC4Flame_00470CA0::UpdateEffectTransform()
{
	if (mEffect)
	{
		cS3DTransform transform;
		SetRotation(transform, 0.0f, mOrientation * 90.0f, 0.0f);
		transform.SetPosition(mPosition);
		mEffect->SetEffectTransform(transform);
	}
}
#pragma code_seg()
