#include <vector>
#include "cS3DMatrix3.h"
#include "cS3DTransform.h"

inline void Transform(const cS3DMatrix3 &matrix, const cS3DVector3 &v, cS3DVector3 &out)
{
	float x = v.x, y = v.y, z = v.z;
	out.x = matrix.rows[0][0] * x + matrix.rows[0][1] * y + matrix.rows[0][2] * z;
	out.y = matrix.rows[1][0] * x + matrix.rows[1][1] * y + matrix.rows[1][2] * z;
	out.z = matrix.rows[2][0] * x + matrix.rows[2][1] * y + matrix.rows[2][2] * z;
}
enum { kPositionChanged = 1 };
__forceinline void TransformVector(const cS3DTransform &self, const cS3DVector3 &v, cS3DVector3 &out)
{
		Transform(self.rotation, v, out);
		out *= self.scale;
	}

__forceinline void Translate(cS3DTransform &self, const cS3DVector3 &offset)
{
		self.position += offset;
		self.changeFlags |= kPositionChanged;
		++self.changeCount;
	}

#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
class cS3DModelInstanceBase_00548BD0
{
public:
	V4 V4 V1
	virtual void GetTransform(cS3DTransform *transform);   // +0x24
};
class cS3DModelInstance_00548BD0 : public virtual cS3DModelInstanceBase_00548BD0
{
public:
	V4 V4 V1 V1 V1
	virtual int GetAnimationFrame();                       // +0x2c
};
class cSC4Automaton_00548BD0_00548BD0
{
public:
	char pad_0x000[0x110];
	std::vector<cS3DModelInstance_00548BD0 *> mModels;              // +0x110
	char pad_0x11c[0x284 - 0x11c];
	std::vector<cS3DVector3> mFrameOffsets;                // +0x284
	void GetFrameTransform(cS3DTransform *transform);
};
#pragma code_seg(".text$00548BD0")
void cSC4Automaton_00548BD0_00548BD0::GetFrameTransform(cS3DTransform *transform)
{
	cS3DModelInstance_00548BD0 *model = mModels[0];
	transform->Reset();
	int frame = model->GetAnimationFrame();
	int count = mFrameOffsets.size();
	if (count == 0)
		return;
	if (frame >= count)
		frame = count - 1;
	cS3DTransform modelTransform;
	model->GetTransform(&modelTransform);
	Translate(*transform, modelTransform.position);
	cS3DVector3 offset;
	TransformVector(modelTransform, mFrameOffsets[frame], offset);
	Translate(*transform, offset);
}
#pragma code_seg()
