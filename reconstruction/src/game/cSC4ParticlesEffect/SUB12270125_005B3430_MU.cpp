#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cS3DMatrix3.h"
#include "cS3DTransform.h"

// Value of a vector component that has not been set, as in the constructor of this class (matched 005B2B50)
union tUnsetComponent_005B3430
{
	int bits;
	float value;
};
extern tUnsetComponent_005B3430 DAT_00b22d70_005B3430;
inline float UnsetValue_005B3430()
{
	union { int bits; float value; } unset_005B3430;
	unset_005B3430.bits = DAT_00b22d70_005B3430.bits;
	return unset_005B3430.value;
}

struct cS3DBox_005B3430
{
	cS3DVector3 low, high;
	cS3DVector3 Center() const { return (high + low) * 0.5f; }
	void Move(const cS3DVector3 &d) { low += d; high += d; }
};
struct ParticlesDescription_005B3430                      // reference-counted without virtual calls
{
	unsigned int AddRef();
	unsigned int Release();              // 0x005B1C80
	unsigned int flags;                  // +0x000
	bool Flag(int bit) const { return (flags >> bit) & 1; }
};
class cISC4ComponentEffect_005B3430
{
public:
	virtual void Start(int transition);
	virtual void Stop_005B3430(int transition);
	virtual void vfn_0x08_005B3430();
	virtual void SetTransforms(const cS3DTransform &localTransform, const cS3DTransform &parentTransform);
};
class cEffectState_005B3430                       // second base (+0x04)
{
public:
	virtual void vfn_0x00_005B3430();
};
class cSC4ParticlesEffect_005B3430 : public cISC4ComponentEffect_005B3430, public cEffectState_005B3430
{
public:
	virtual void SetTransforms(const cS3DTransform &localTransform, const cS3DTransform &parentTransform);
	char pad_0x08[0x1c];
	cRZAutoRefCount<ParticlesDescription_005B3430> description;   // +0x24
	char pad_0x28[0x64];
	cS3DTransform local;                 // +0x8c
	cS3DTransform parent;                // +0xc4
	char pad_0xfc[0x98];
	cS3DVector3 worldPosition;                  // +0x194
	cS3DBox_005B3430 worldBounds;                 // +0x1a0
	char pad_0x1b8[0x48];
	cS3DBox_005B3430 modelBounds;                 // +0x200
	char pad_0x218[2];
	bool field_0x21a;                    // +0x21a
};
#pragma code_seg(".text$005B3430")
void cSC4ParticlesEffect_005B3430::SetTransforms(const cS3DTransform &localTransform, const cS3DTransform &parentTransform)
{
	local = localTransform;
	parent = parentTransform;
	if (!field_0x21a && description->Flag(12))
	{
		cS3DVector3 unset_005B3430(UnsetValue_005B3430());
		local.SetPosition(unset_005B3430);
		parent.SetPosition(unset_005B3430);
		worldBounds.high = modelBounds.high;
		worldBounds.low = modelBounds.low;
		worldPosition = worldBounds.Center();
	}
	cS3DVector3 oldPosition = worldPosition;
	worldPosition = local.position;
	parent.TransformPoint(worldPosition);
	worldBounds.Move(worldPosition - oldPosition);
}
#pragma code_seg()
