#include "cSC4Watercraft.h"

extern "C" double acos(double);
#pragma intrinsic(sqrt, acos)
extern const float DAT_00b0a18c_00567ED0;   // 1.0f
extern const float DAT_00a9da5c_00567ED0;   // degrees for each radian

__forceinline void Normalize(cS3DVector3 &vector)
{
	float scale = DAT_00b0a18c_00567ED0 / vector.Length();
	vector.x *= scale;
	vector.y *= scale;
	vector.z *= scale;
}

#pragma code_seg(".text$00567ED0")
bool cSC4Watercraft::Helper_OrientationCloseEnough(cS3DVector3 other)
{
	float scale = DAT_00b0a18c_00567ED0 / other.Length();
	other *= scale;
	Normalize(direction);
	float dot = other.x * direction.x + other.y * direction.y + other.z * direction.z;
	float cosine;
	if (dot < -1.0f)
		cosine = -1.0f;
	else if (dot > 1.0f)
		cosine = 1.0f;
	else
		cosine = dot;
	float degrees = acos(cosine) * DAT_00a9da5c_00567ED0;
	return degrees < 2.0f;
}
#pragma code_seg()
