#pragma intrinsic(memcmp)
#include <string.h>
#include <string>
#include <map>
#include "cRZString.h"
typedef unsigned int uint32_t;

struct cISC4VisualEffect_005E8810
{
	virtual void vfn_0x00_005E8810(); virtual void vfn_0x04_005E8810();
	virtual uint32_t Release();        // +0x08
	virtual void vfn_0x0c_005E8810();
	virtual void Stop(bool immediate); // +0x10
};
struct cISC4EffectsManager_005E8810
{
	virtual void vfn_0x00_005E8810(); virtual void vfn_0x04_005E8810(); virtual void vfn_0x08_005E8810(); virtual void vfn_0x0c_005E8810(); virtual void vfn_0x10_005E8810(); virtual void vfn_0x14_005E8810(); virtual void vfn_0x18_005E8810();
	virtual bool CreateVisualEffect(const char *name, cISC4VisualEffect_005E8810 **effect); // +0x1c
};
#define V1_005E8810(o) virtual void vfn_##o();
struct cISC4City_005E8810
{
	V1_005E8810(0x00) V1_005E8810(0x04) V1_005E8810(0x08) V1_005E8810(0x0c) V1_005E8810(0x10) V1_005E8810(0x14) V1_005E8810(0x18) V1_005E8810(0x1c) V1_005E8810(0x20) V1_005E8810(0x24) V1_005E8810(0x28) V1_005E8810(0x2c) V1_005E8810(0x30) V1_005E8810(0x34) V1_005E8810(0x38) V1_005E8810(0x3c)
	V1_005E8810(0x40) V1_005E8810(0x44) V1_005E8810(0x48) V1_005E8810(0x4c) V1_005E8810(0x50) V1_005E8810(0x54) V1_005E8810(0x58) V1_005E8810(0x5c) V1_005E8810(0x60) V1_005E8810(0x64) V1_005E8810(0x68) V1_005E8810(0x6c) V1_005E8810(0x70) V1_005E8810(0x74) V1_005E8810(0x78) V1_005E8810(0x7c)
	V1_005E8810(0x80) V1_005E8810(0x84) V1_005E8810(0x88) V1_005E8810(0x8c) V1_005E8810(0x90) V1_005E8810(0x94) V1_005E8810(0x98) V1_005E8810(0x9c) V1_005E8810(0xa0) V1_005E8810(0xa4) V1_005E8810(0xa8) V1_005E8810(0xac) V1_005E8810(0xb0) V1_005E8810(0xb4) V1_005E8810(0xb8) V1_005E8810(0xbc)
	V1_005E8810(0xc0) V1_005E8810(0xc4) V1_005E8810(0xc8) V1_005E8810(0xcc) V1_005E8810(0xd0) V1_005E8810(0xd4) V1_005E8810(0xd8) V1_005E8810(0xdc) V1_005E8810(0xe0) V1_005E8810(0xe4) V1_005E8810(0xe8) V1_005E8810(0xec) V1_005E8810(0xf0) V1_005E8810(0xf4) V1_005E8810(0xf8) V1_005E8810(0xfc)
	V1_005E8810(0x100) V1_005E8810(0x104) V1_005E8810(0x108) V1_005E8810(0x10c) V1_005E8810(0x110) V1_005E8810(0x114) V1_005E8810(0x118) V1_005E8810(0x11c) V1_005E8810(0x120) V1_005E8810(0x124) V1_005E8810(0x128) V1_005E8810(0x12c) V1_005E8810(0x130) V1_005E8810(0x134) V1_005E8810(0x138) V1_005E8810(0x13c)
	V1_005E8810(0x140) V1_005E8810(0x144) V1_005E8810(0x148) V1_005E8810(0x14c) V1_005E8810(0x150)
	virtual cISC4EffectsManager_005E8810 *GetEffectsManager(); // +0x154
};
extern cISC4City_005E8810 *gCity_005E8810; // 0xB43CEC
struct sEffectEntry_005E8810
{
	cISC4VisualEffect_005E8810 *effect;
	uint32_t records;
	cRZString name;
};
typedef std::map<cRZString, sEffectEntry_005E8810> EffectMap_005E8810;
struct cSC4ModelRegEffects_005E8810
{
	virtual void vfn_0x00_005E8810(); virtual void vfn_0x04_005E8810(); virtual void vfn_0x08_005E8810(); virtual void vfn_0x0c_005E8810(); virtual void vfn_0x10_005E8810(); virtual void vfn_0x14_005E8810(); virtual void vfn_0x18_005E8810(); virtual void vfn_0x1c_005E8810();
	virtual cISC4VisualEffect_005E8810 *AddEffect(const cRZString &key, const cRZString &effectName, uint32_t records); // +0x20
	uint32_t field_0x04;
	EffectMap_005E8810 effects; // +0x08
};
#pragma code_seg(".text$005E8810")
cISC4VisualEffect_005E8810 *cSC4ModelRegEffects_005E8810::AddEffect(const cRZString &key, const cRZString &effectName, uint32_t records)
{
	cISC4VisualEffect_005E8810 *result = 0;
	cISC4EffectsManager_005E8810 *manager = gCity_005E8810->GetEffectsManager();
	EffectMap_005E8810::iterator it = effects.find(key);
	if (it != effects.end())
	{
		if (it->second.effect)
		{
			it->second.effect->Stop(true);
			it->second.effect->Release();
			it->second.effect = 0;
		}
	}
	else
	{
		std::pair<EffectMap_005E8810::iterator, bool> inserted = effects.insert(EffectMap_005E8810::value_type(key, sEffectEntry_005E8810()));
		if (inserted.second)
			it = inserted.first;
	}
	if (it != effects.end())
	{
		sEffectEntry_005E8810 &entry = it->second;
		entry.effect = 0;
		if (manager->CreateVisualEffect(effectName.ToChar(), &entry.effect))
		{
			entry.records = records;
			entry.name = effectName;
			result = entry.effect;
		}
		else
			effects.erase(it);
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
