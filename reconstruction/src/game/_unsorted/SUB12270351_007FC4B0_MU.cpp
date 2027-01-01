#include "cS3DTransform.h"
#pragma intrinsic(sin, cos)
// codegen-only: __forceinline on the two functions below, each group tested as plain inline: calls are left in SetRotation, the binary has none
__forceinline void SetRotation(cS3DMatrix3 &matrix, float x, float y, float z)
{
	float cosX = (float)cos(x), sinX = (float)sin(x);
	float cosY = (float)cos(y), sinY = (float)sin(y);
	float cosZ = (float)cos(z), sinZ = (float)sin(z);
	float cosXsinY = cosX * sinY, sinXsinY = sinX * sinY;
	matrix.rows[0][0] = cosZ * cosY;
	matrix.rows[0][1] = -(sinZ * cosY);
	matrix.rows[0][2] = sinY;
	matrix.rows[1][0] = sinXsinY * cosZ + sinZ * cosX;
	matrix.rows[1][1] = cosZ * cosX - sinXsinY * sinZ;
	matrix.rows[1][2] = -(cosY * sinX);
	matrix.rows[2][0] = sinZ * sinX - cosXsinY * cosZ;
	matrix.rows[2][1] = cosXsinY * sinZ + cosZ * sinX;
	matrix.rows[2][2] = cosY * cosX;
}
__forceinline void SetRotation(cS3DTransform &transform, const float *angles)
{
	::SetRotation(transform.rotation, angles[0], angles[1], angles[2]);
	transform.changeFlags |= cS3DTransform::kRotated;
	transform.changeCount++;
}
// TODO(layout): only the transform is known; the class name is a guess
struct AnimatedModel_007FC4B0
{
	char pad_0x0[0x38];
	cS3DTransform transform;  // +0x38
	int SetRotation(const float *angles);
};
#pragma code_seg(".text$007FC4B0")
// virtual slot 3; an angle of -100.0f means "keep this axis".
int AnimatedModel_007FC4B0::SetRotation(const float *angles)
{
	int axes = 0;
	if (angles[0] != -100.0f) axes = 1;
	if (angles[1] != -100.0f) axes += 2;
	if (angles[2] != -100.0f) axes += 4;
	switch (axes)
	{
	case 1:
		transform.ClearRotation();
		transform.RotateX(angles[0]);
		break;
	case 2:
		transform.ClearRotation();
		transform.RotateY(angles[1]);
		break;
	case 3:
		transform.ClearRotation();
		transform.RotateX(angles[0]);
		transform.RotateY(angles[1]);
		break;
	case 4:
		transform.ClearRotation();
		transform.RotateZ(angles[2]);
		break;
	case 5:
		transform.ClearRotation();
		transform.RotateX(angles[0]);
		transform.RotateZ(angles[2]);
		break;
	case 6:
		transform.ClearRotation();
		transform.RotateY(angles[1]);
		transform.RotateZ(angles[2]);
		break;
	case 7:
		::SetRotation(transform, angles);
		break;
	}
	return 0;
}
#pragma code_seg()
