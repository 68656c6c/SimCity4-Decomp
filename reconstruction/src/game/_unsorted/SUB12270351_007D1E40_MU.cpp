#include <hash_map>
#include "gzcom.h"

extern const float DAT_00b4e2d4_007D1E40;                     // the default component of a vector

template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : p(0) {}
	cRZAutoRefCount(T *q) : p(q) { if (p) p->AddRef(); }
	cRZAutoRefCount(const cRZAutoRefCount &other) : p(other.p) { if (p) p->AddRef(); }
	~cRZAutoRefCount() { if (p) p->Release(); }
	cRZAutoRefCount &operator=(T *q);                // 0x005447B0
	T *operator->() const { return p; }
	operator T *() const { return p; }

	T *p;
};

struct cS3DVector3_007D1E40
{
	float x, y, z;
	cS3DVector3_007D1E40() : x(DAT_00b4e2d4_007D1E40), y(DAT_00b4e2d4_007D1E40), z(DAT_00b4e2d4_007D1E40) {}
	cS3DVector3_007D1E40(float x, float y, float z) : x(x), y(y), z(z) {}
	cS3DVector3_007D1E40(const cS3DVector3_007D1E40 &o) : x(o.x), y(o.y), z(o.z) {}
	void Set(float a, float b, float c) { x = a; y = b; z = c; }
};
struct cS3DMatrix3_007D1E40
{
	float m[3][3];
	void SetIdentity()                               // column by column, as in the integrated 0x005D00F0
	{
		m[0][0] = 1.0f; m[1][0] = 0.0f; m[2][0] = 0.0f;
		m[0][1] = 0.0f; m[1][1] = 1.0f; m[2][1] = 0.0f;
		m[0][2] = 0.0f; m[1][2] = 0.0f; m[2][2] = 1.0f;
	}
};
struct cS3DTransform_007D1E40                                 // laid out as in the integrated 0x005D00F0
{
	enum { kHasPosition = 1, kHasScale = 2 };

	uint8_t changeCount;
	uint8_t changeFlags;
	cS3DMatrix3_007D1E40 rotation;                            // +0x04
	cS3DVector3_007D1E40 position;                              // +0x28
	float scale;                                     // +0x34

	// codegen-only: __forceinline as in the integrated 0x005D00F0, plain inline leaves a call
	__forceinline cS3DTransform_007D1E40()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		position.Set(0.0f, 0.0f, 0.0f);
		changeFlags = 0;
		changeCount = 0;
	}
	void SetPosition(const cS3DVector3_007D1E40 &newPosition)
	{
		position = newPosition;
		changeFlags |= kHasPosition;
		changeCount++;
	}
	// codegen-only: __forceinline because plain inline leaves a call; the original expands both uses
	__forceinline void SetScale(float newScale)
	{
		scale = newScale;
		if (newScale == 1.0f)
			changeFlags &= ~kHasScale;
		else
			changeFlags |= kHasScale;
		changeCount++;
	}
};

class cIOccupant_007D1E40 : public cIGZUnknown                // TODO(layout): the names of the slots are not known
{
public:
	virtual void vfn_0x0c_007D1E40() = 0;
	virtual void vfn_0x10_007D1E40() = 0;
	virtual void vfn_0x14_007D1E40() = 0;
	virtual void vfn_0x18_007D1E40() = 0;
	virtual void vfn_0x1c_007D1E40() = 0;
	virtual void vfn_0x20_007D1E40() = 0;
	virtual void vfn_0x24_007D1E40() = 0;
	virtual void vfn_0x28_007D1E40() = 0;
	virtual void vfn_0x2c_007D1E40() = 0;
	virtual void vfn_0x30_007D1E40() = 0;
	virtual void vfn_0x34_007D1E40() = 0;
	virtual void vfn_0x38_007D1E40() = 0;
	virtual void GetPosition(cS3DVector3_007D1E40 *position) = 0;     // +0x3c
};
class cISC4LotManager_007D1E40 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007D1E40() = 0;
	virtual void vfn_0x10_007D1E40() = 0;
	virtual void vfn_0x14_007D1E40() = 0;
	virtual void vfn_0x18_007D1E40() = 0;
	virtual void vfn_0x1c_007D1E40() = 0;
	virtual void vfn_0x20_007D1E40() = 0;
	virtual void vfn_0x24_007D1E40() = 0;
	virtual void vfn_0x28_007D1E40() = 0;
	virtual void vfn_0x2c_007D1E40() = 0;
	virtual void vfn_0x30_007D1E40() = 0;
	virtual void vfn_0x34_007D1E40() = 0;
	virtual cIOccupant_007D1E40 *GetOccupant(uint32_t id) = 0;        // +0x38
};
class cIEffect_007D1E40 : public cIGZUnknown
{
public:
	virtual void Start(int) = 0;                             // +0x0c
	virtual void vfn_0x10_007D1E40() = 0;
	virtual void vfn_0x14_007D1E40() = 0;
	virtual void vfn_0x18_007D1E40() = 0;
	virtual void vfn_0x1c_007D1E40() = 0;
	virtual void SetTransform(const cS3DTransform_007D1E40 &transform) = 0;   // +0x20
};
class cISC4EffectsManager_007D1E40 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007D1E40() = 0;
	virtual void vfn_0x10_007D1E40() = 0;
	virtual void vfn_0x14_007D1E40() = 0;
	virtual void vfn_0x18_007D1E40() = 0;
	virtual bool CreateVisualEffect(const char *name, cIEffect_007D1E40 **effect) = 0;   // +0x1c
};
extern cISC4LotManager_007D1E40 *DAT_00b43d08_007D1E40;
extern cISC4EffectsManager_007D1E40 *DAT_00b43d1c_007D1E40;

struct tOccupantEffect_007D1E40
{
	tOccupantEffect_007D1E40() {}

	cRZAutoRefCount<cIEffect_007D1E40> effect;
	float scale;
	bool active;
};
typedef std::hash_map<unsigned long, tOccupantEffect_007D1E40> tOccupantEffectMap_007D1E40;

class cOccupantEffects_007D1E40
{
public:
	void ShowEffect(uint32_t occupantId, float scale, const char *effectName);

	tOccupantEffectMap_007D1E40 effects;
};

#pragma code_seg(".text$007D1E40")
void cOccupantEffects_007D1E40::ShowEffect(uint32_t occupantId, float scale, const char *effectName)
{
	cRZAutoRefCount<cIOccupant_007D1E40> occupant_007D1E40(DAT_00b43d08_007D1E40->GetOccupant(occupantId));
	cS3DVector3_007D1E40 position;
	if (!occupant_007D1E40)
		return;
	occupant_007D1E40->GetPosition(&position);
	tOccupantEffectMap_007D1E40::iterator it;
	it = effects.find(occupantId);
	if (it != effects.end())
	{
		if (it->second.scale != scale)
		{
			cRZAutoRefCount<cIEffect_007D1E40> &effect = it->second.effect;
			if (effect)
			{
				cS3DTransform_007D1E40 transform;
				transform.SetPosition(position);
				transform.SetScale(scale * 2.0f);
				effect->SetTransform(transform);
			}
		}
		it->second.active = true;
	}
	else
	{
		cS3DTransform_007D1E40 transform;
		cIEffect_007D1E40 *effect;
		if (DAT_00b43d1c_007D1E40->CreateVisualEffect(effectName, &effect))
		{
			transform.SetPosition(position);
			transform.SetScale(scale * 2.0f);
			effect->SetTransform(transform);
			effect->Start(0);
			tOccupantEffect_007D1E40 &entry = effects[occupantId];
			entry.active = true;
			entry.scale = scale;
			entry.effect = effect;
			effect->Release();
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
