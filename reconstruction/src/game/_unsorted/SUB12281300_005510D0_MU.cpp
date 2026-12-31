// cSC4TrafficAutomaton: moves a position sideways, off the line between the two ends of the path.
#include <math.h>
#include <vector>
#include "cS3DTransform.h"
#pragma intrinsic(sqrt, fabs, sin, cos)
extern const float DAT_00b0a07c_005510D0;      // 1.0f
extern float DAT_00b2293c_005510D0;            // fill value of an unset vector component

// codegen-only: the __forceinline marks here and in cS3DTransform; the binary expands these functions, and each one alone as a plain
// member no longer matches (rel 0.02 to 0.48).
__forceinline float LengthSquared(const cS3DVector3 &vector)
{ float sum = vector.z * vector.z; sum += vector.y * vector.y; sum += vector.x * vector.x; return sum; }

__forceinline float Length(const cS3DVector3 &vector)
{ return (float)sqrt(LengthSquared(vector)); }

__forceinline void Normalize(cS3DVector3 &vector)
{ vector *= DAT_00b0a07c_005510D0 / Length(vector); }

// class names inferred
#define SLOT(n) virtual void vfn_##n();
#define SLOT4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)
struct cAutomatonPart_005510D0 { char pad_0x00[0x4c]; float field_0x4c; };
struct cAutomatonInfo_005510D0 { char pad_0x00[0x24]; cAutomatonPart_005510D0 *part; };
float __cdecl FUN_007f82f0_005510D0(float x, float z);   // angle of a direction
class cSC4TrafficAutomaton_005510D0
{
public:
	SLOT4(0x0) SLOT4(0x1) SLOT4(0x2) SLOT4(0x3) SLOT4(0x4) SLOT4(0x5) SLOT4(0x6) SLOT4(0x7)
	SLOT4(0x8) SLOT4(0x9) SLOT4(0xa) SLOT4(0xb) SLOT4(0xc) SLOT4(0xd)
	virtual cAutomatonInfo_005510D0 *vfn_0xe0();
	char pad_0x04[0xb4 - 4];
	int field_0xb4;
	int field_0xb8;
	char pad_0xbc[0x1f8 - 0xbc];
	std::vector<cS3DVector3> *path; // +0x1f8
	char pad_0x1fc[4];
	float field_0x200;              // sideways offset
	void ApplySideOffset(cS3DVector3 *position);
};
#pragma code_seg(".text$005510D0")
void cSC4TrafficAutomaton_005510D0::ApplySideOffset(cS3DVector3 *position)
{
	float offset = field_0x200;
	if (field_0xb4 != field_0xb8)
	{
		cAutomatonInfo_005510D0 *info = vfn_0xe0();
		if (info && info->part)
			offset += info->part->field_0x4c;
	}
	if (!(fabsf(offset) < 0.0001f))
	{
		// one unit to the side, the side is chosen by the half plane of the direction
		cS3DVector3 shift(-1.0f, 0.0f, 0.0f);
		cS3DVector3 diagonal(1.0f, 0.0f, 1.0f);
		Normalize(diagonal);
		cS3DVector3 direction = path->back() - path->front();
		float length = Length(direction);
		direction *= DAT_00b0a07c_005510D0 / length;
		if (direction.Dot(diagonal) < 0.0f)
			shift.x = 1.0f;
		cS3DTransform transform(DAT_00b2293c_005510D0);
		transform.RotateY(FUN_007f82f0_005510D0(direction[0], direction[2]));
		transform.TransformVector(shift);
		*position += shift * offset;
	}
}
#pragma code_seg()
