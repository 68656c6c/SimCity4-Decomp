// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include "cSC4EffectsManager.h"
#include "cIGZCommandParameterSet.h"
#include "cISC4GameDataRegistry.h"
#include "cRZString.h"
#include "cRZVariant.h"

extern float DAT_00b22c5c_0058F720;          // fill value of an unset vector component

struct cS3DVector3_0058F720
{
	float x, y, z;
	cS3DVector3_0058F720() : x(DAT_00b22c5c_0058F720), y(DAT_00b22c5c_0058F720), z(DAT_00b22c5c_0058F720) {}
	cS3DVector3_0058F720(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_0058F720 &operator=(const cS3DVector3_0058F720 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	void Set(float x_, float y_, float z_) { x = x_; y = y_; z = z_; }
	float &operator[](int i) { return (&x)[i]; }
};
// same members as in 0055E550
// codegen-only: __forceinline on the two constructors, each tested alone as a plain member: cl leaves a call, the binary expands both
struct cS3DMatrix3_0058F720
{
	cS3DVector3_0058F720 rows[3];
	__forceinline cS3DMatrix3_0058F720() {}
	void SetIdentity()
	{
		SetColumn_0058F720(0, cS3DVector3_0058F720(1.0f, 0.0f, 0.0f));
		SetColumn_0058F720(1, cS3DVector3_0058F720(0.0f, 1.0f, 0.0f));
		SetColumn_0058F720(2, cS3DVector3_0058F720(0.0f, 0.0f, 1.0f));
	}
	void SetColumn_0058F720(int i, const cS3DVector3_0058F720 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
};
struct cS3DTransform_0058F720
{
	unsigned char changeCount_0058F720;
	unsigned char changeFlags_0058F720;      // 1: moved, 2: scaled, 4: rotated
	cS3DMatrix3_0058F720 rotation;           // +0x04
	cS3DVector3_0058F720 position;           // +0x28
	float scale;                    // +0x34
	__forceinline cS3DTransform_0058F720() : changeCount_0058F720(0), changeFlags_0058F720(0) { SetIdentity(); }
	void SetIdentity()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		position.Set(0.0f, 0.0f, 0.0f);
		changeFlags_0058F720 = 0;
		changeCount_0058F720 = 0;
	}
	void SetPosition(const cS3DVector3_0058F720 &place)
	{
		position = place;
		changeFlags_0058F720 |= 1;
		changeCount_0058F720++;
	}
};

#pragma code_seg(".text$0058F720")
// A function of the game data registry (name, x, y, z): starts the named effect at the given place.
bool cSC4EffectsManager::sCreateEffect(void *state, cIGZCommandParameterSet *arguments, cIGZCommandParameterSet *results, cISC4GameDataRegistry *registry)
{
	cISC4EffectsManager *effects = static_cast<cISC4EffectsManager *>(registry->GetEntryContext(registry->GetEntryID(state)));
	bool created = false;
	cRZAutoRefCount<cISC4VisualEffect> effect;
	if (effects)
	{
		cRZString name;
		cS3DVector3_0058F720 position;
		(*arguments)[0]->GetValString(name);
		(*arguments)[1]->GetValFloat32(position.x);
		(*arguments)[2]->GetValFloat32(position.y);
		(*arguments)[3]->GetValFloat32(position.z);
		if (effects->CreateVisualEffect(name.ToChar(), reinterpret_cast<cISC4VisualEffect **>(effect.AsPPVoid())))
		{
			created = true;
			cS3DTransform_0058F720 transform;
			transform.SetPosition(position);
			effect->SetSourceTransform(reinterpret_cast<cS3DTransform &>(transform));
			effect->Start(0);
		}
	}
	results->SetParameter(1, cRZVariant(created));
	return true;
}
#pragma code_seg()
