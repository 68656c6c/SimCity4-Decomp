#include "cS3DMatrix3.h"
#include "cS3DBox3.h"
#include "cS3DModelInstanceBase.h"
#include "cS3DTransform.h"

template <class T> inline void Swap(T &a, T &b) { T t = a; a = b; b = t; }

inline void Transpose(cS3DMatrix3 &matrix)
{
	Swap(matrix.rows[0][1], matrix.rows[1][0]);
	Swap(matrix.rows[0][2], matrix.rows[2][0]);
	Swap(matrix.rows[1][2], matrix.rows[2][1]);
}
void TransformBox_005CAA20(const cS3DTransform *transform, cS3DBox3 *box); // 0x7F8170

class cSC4ConstructionOccupantBase_005CAA20
{
public:
	virtual void vfn_0x00_005CAA20();
	char pad_0x04[0x4];      // TODO(layout): the other bases and members
};
// The function is entered with `this` at the virtual base (behind its vtordisp field).
class cSC4ConstructionOccupant_005CAA20 : public cSC4ConstructionOccupantBase_005CAA20, public virtual cS3DModelInstanceBase
{
public:
	cSC4ConstructionOccupant_005CAA20();
	virtual void GetBoundingBox(cS3DBox3 *box);

	cS3DTransform transform; // 0x12c in front of the virtual base
	cS3DBox3 bounds;
	char pad_0x5c[0xd8];
};
#pragma code_seg(".text$005CAA20")
void cSC4ConstructionOccupant_005CAA20::GetBoundingBox(cS3DBox3 *box)
{
	box->max = bounds.max;
	box->min = bounds.min;
	cS3DTransform toLocal_005CAA20(transform);
	toLocal_005CAA20.position = -toLocal_005CAA20.position;
	if (toLocal_005CAA20.changeFlags & cS3DTransform::kRotated)
	{
		Transpose(toLocal_005CAA20.rotation);
		toLocal_005CAA20.position = toLocal_005CAA20.rotation * toLocal_005CAA20.position;
	}
	if (toLocal_005CAA20.changeFlags & cS3DTransform::kScaled)
	{
		toLocal_005CAA20.scale = 1.0f / toLocal_005CAA20.scale;
		toLocal_005CAA20.position *= toLocal_005CAA20.scale;
	}
	toLocal_005CAA20.changeCount = 1;
	TransformBox_005CAA20(&toLocal_005CAA20, box);
}
#pragma code_seg()
