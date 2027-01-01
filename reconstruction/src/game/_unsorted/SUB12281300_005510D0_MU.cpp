// cSC4TrafficAutomaton: moves a position sideways, off the line between the two ends of the path.
#include <math.h>
#include "cS3DTransform.h"
#include "cSC4TrafficAutomaton.h"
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

float __cdecl FUN_007f82f0_005510D0(float x, float z);   // angle of a direction
#pragma code_seg(".text$005510D0")
void cSC4TrafficAutomaton::OffsetPathPoint(cS3DVector3 &point)
{
	float offset = pathOffset;
	if (!states.empty())
	{
		tAutomataState *state = GetState();
		if (state && state->behavior)
			offset += state->behavior->pathOffset;
	}
	if (!(fabsf(offset) < 0.0001f))
	{
		// one unit to the side, the side is chosen by the half plane of the direction
		cS3DVector3 shift(-1.0f, 0.0f, 0.0f);
		cS3DVector3 diagonal(1.0f, 0.0f, 1.0f);
		Normalize(diagonal);
		cS3DVector3 pathDirection = path->back() - path->front();
		float length = Length(pathDirection);
		pathDirection *= DAT_00b0a07c_005510D0 / length;
		if (pathDirection.Dot(diagonal) < 0.0f)
			shift.x = 1.0f;
		cS3DTransform transform(DAT_00b2293c_005510D0);
		transform.RotateY(FUN_007f82f0_005510D0(pathDirection[0], pathDirection[2]));
		transform.TransformVector(shift);
		point += shift * offset;
	}
}
#pragma code_seg()
