#include <hash_map>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cS3DMatrix3.h"
#include "cISC4EffectsManager.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cS3DTransform.h"

extern const float DAT_00b4e2d4_007D1E40;                     // the default component of a vector

class cIEffect_007D1E40 : public cIGZUnknown
{
public:
	virtual void Start(int) = 0;                             // +0x0c
	virtual void vfn_0x10_007D1E40() = 0;
	virtual void vfn_0x14_007D1E40() = 0;
	virtual void vfn_0x18_007D1E40() = 0;
	virtual void vfn_0x1c_007D1E40() = 0;
	virtual void SetTransform(const cS3DTransform &transform) = 0;   // +0x20
};
extern cISC4LotManager *DAT_00b43d08_007D1E40;
extern cISC4EffectsManager *DAT_00b43d1c_007D1E40;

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
	cRZAutoRefCount<cISC4Lot> occupant_007D1E40(DAT_00b43d08_007D1E40->GetOccupantLot(reinterpret_cast<cISC4Occupant *>(occupantId)));
	cS3DVector3 position(DAT_00b4e2d4_007D1E40);
	if (!occupant_007D1E40)
		return;
	occupant_007D1E40->GetCenter(reinterpret_cast<float *>(&position));
	tOccupantEffectMap_007D1E40::iterator it;
	it = effects.find(occupantId);
	if (it != effects.end())
	{
		if (it->second.scale != scale)
		{
			cRZAutoRefCount<cIEffect_007D1E40> &effect = it->second.effect;
			if (effect)
			{
				cS3DTransform transform;
				transform.SetPosition(position);
				transform.SetScale(scale * 2.0f);
				effect->SetTransform(transform);
			}
		}
		it->second.active = true;
	}
	else
	{
		cS3DTransform transform;
		cIEffect_007D1E40 *effect;
		if (DAT_00b43d1c_007D1E40->CreateVisualEffect(effectName, reinterpret_cast<cISC4VisualEffect **>(&effect)))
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
