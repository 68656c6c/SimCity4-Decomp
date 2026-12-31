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
void TransformBox_0061B1D0(const cS3DTransform *transform, cS3DBox3 *box); // 0x7F8170

class cSC4NetworkOccupantBase_0061B1D0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20_0061B1D0(); virtual void vfn_0x24_0061B1D0();
	virtual void GetExtents_0061B1D0(cS3DVector3 *min, cS3DVector3 *max); // +0x28
	char pad_0x04[0x58];                                         // TODO(layout): the other bases and members
};
// The function is entered with `this` at the virtual base (+0x178, behind its vtordisp field).
class cSC4NetworkOccupant_0061B1D0 : public cSC4NetworkOccupantBase_0061B1D0, public virtual cS3DModelInstanceBase
{
public:
	cSC4NetworkOccupant_0061B1D0();
	virtual void GetBoundingBox(cS3DBox3 *box);

	cS3DTransform transform;   // +0x60
	char pad_0x98[0xdc];
};
#pragma code_seg(".text$0061B1D0")
void cSC4NetworkOccupant_0061B1D0::GetBoundingBox(cS3DBox3 *box)
{
	GetExtents_0061B1D0(&box->min, &box->max);
	cS3DTransform toLocal_0061B1D0(transform);
	toLocal_0061B1D0.position = -toLocal_0061B1D0.position;
	if (toLocal_0061B1D0.changeFlags & cS3DTransform::kRotated)
	{
		Transpose(toLocal_0061B1D0.rotation);
		toLocal_0061B1D0.position = toLocal_0061B1D0.rotation * toLocal_0061B1D0.position;
	}
	if (toLocal_0061B1D0.changeFlags & cS3DTransform::kScaled)
	{
		toLocal_0061B1D0.scale = 1.0f / toLocal_0061B1D0.scale;
		toLocal_0061B1D0.position *= toLocal_0061B1D0.scale;
	}
	toLocal_0061B1D0.changeCount = 1;
	TransformBox_0061B1D0(&toLocal_0061B1D0, box);
}
#pragma code_seg()
