#include "cS3DMatrix3.h"
#include "cS3DBox3.h"
#include "cSC4NetworkOccupant.h"

template <class T> inline void Swap(T &a, T &b) { T t = a; a = b; b = t; }

inline void Transpose(cS3DMatrix3 &matrix)
{
	Swap(matrix.rows[0][1], matrix.rows[1][0]);
	Swap(matrix.rows[0][2], matrix.rows[2][0]);
	Swap(matrix.rows[1][2], matrix.rows[2][1]);
}
void TransformBox_0061B1D0(const cS3DTransform *transform, cS3DBox3 *box); // 0x7F8170

#pragma code_seg(".text$0061B1D0")
void cSC4NetworkOccupant::GetBounds(cS3DBoundingBox &bounds)
{
	cS3DBox3 *box = reinterpret_cast<cS3DBox3 *>(&bounds);   // one class under two names
	GetBoundingBox(&box->min, &box->max);
	cS3DTransform toLocal(transform);
	toLocal.position = -toLocal.position;
	if (toLocal.changeFlags & cS3DTransform::kRotated)
	{
		Transpose(toLocal.rotation);
		toLocal.position = toLocal.rotation * toLocal.position;
	}
	if (toLocal.changeFlags & cS3DTransform::kScaled)
	{
		toLocal.scale = 1.0f / toLocal.scale;
		toLocal.position *= toLocal.scale;
	}
	toLocal.changeCount = 1;
	TransformBox_0061B1D0(&toLocal, box);
}
#pragma code_seg()
