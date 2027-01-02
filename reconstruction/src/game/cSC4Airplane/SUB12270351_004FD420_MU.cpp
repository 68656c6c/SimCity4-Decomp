// Turns the airplane and stores the angle of the rotation from its model direction to the new one.
#include <math.h>
#include "cSC4Airplane.h"
#pragma intrinsic(sqrt, fabs, acos)

extern const float DAT_00b098f4_004FD420;    // 1.0f

// a loop over the components: the binary keeps the factor on the x87 stack after the last product
inline void Scale_004FD420(cS3DVector3 &vector, float factor) { for (int i = 0; i < 3; ++i) vector[i] *= factor; }
inline cS3DVector3 Scaled_004FD420(const cS3DVector3 &vector, float factor) { cS3DVector3 product(vector); Scale_004FD420(product, factor); return product; }
inline float Dot_004FD420(const cS3DVector3 &a, const cS3DVector3 &b) { return a.x * b.x + (a.y * b.y + a.z * b.z); }
inline void Normalize_004FD420(cS3DVector3 &vector) { Scale_004FD420(vector, DAT_00b098f4_004FD420 / (float)sqrt(Dot_004FD420(vector, vector))); }
extern const cS3DVector3 DAT_00b09904_004FD420;    // (0, 0, 1), the direction of the model

struct cS3DQuaternion_004FD420
{
	cS3DVector3 axis;
	float w;
	// Shortest rotation that turns one direction into the other; the same code is expanded in 00535560.
	// codegen-only: __forceinline, the plain member stays a call (tested), the binary expands it.
	__forceinline void SetRotationBetween(const cS3DVector3 &from, const cS3DVector3 &to)
	{
		float cosine = Dot_004FD420(from, to);
		if (cosine >= 0.9999f)
		{
			axis.Set(0.0f, 0.0f, 0.0f);
			w = 1.0f;
		}
		else if (cosine <= -0.9999f)
		{
			// opposite directions: any axis will do; (0, x, -y) is what the binary computes, although it is not at a right angle
			w = 0.0f;
			axis.Set(0.0f, from.x, -from.y);
			// the binary squares from.x read from the source vector and the negated from.y
			if (from.x * from.x + axis.z * axis.z < 0.0001f * 0.0001f)
				axis.Set(-from.z, 0.0f, from.x);
			Normalize_004FD420(axis);
		}
		else
		{
			cS3DVector3 normal = from.Cross(to);
			Normalize_004FD420(normal);
			axis = Scaled_004FD420(normal, (float)sqrt((1.0f - cosine) * 0.5f));
			w = (float)sqrt((1.0f + cosine) * 0.5f);
		}
	}
};

#pragma code_seg(".text$004FD420")
void cSC4Airplane::SetOrientation(const cS3DVector3 &orientation)
{
	cSC4Automaton::SetOrientation(orientation);
	cS3DQuaternion_004FD420 rotation;
	rotation.SetRotationBetween(DAT_00b09904_004FD420, direction);
	float sine = (float)sqrt(1.0f - rotation.w * rotation.w);
	float angle = (float)acos(rotation.w) * 2.0f;
	cS3DVector3 axis = Scaled_004FD420(rotation.axis, fabs(sine) < 0.0001f ? 1.0f : 1.0f / sine);
	if (axis.y > 0.0f)
		angle = -angle;
	heading = angle;
}
#pragma code_seg()
