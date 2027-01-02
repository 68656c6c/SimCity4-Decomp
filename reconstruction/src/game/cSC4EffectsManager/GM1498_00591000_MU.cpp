#include "cSC4EffectsManager.h"

// The list of effects grows by _M_insert_overflow() at 0x0058FF70. The name files have it for the vector of this type, so the source keeps the type for that call.
struct Ref_591_00591000
{
	Ref_591_00591000(cSC4DynamicParticleEffect *newEffect) : p(newEffect) { p->AddRef(); }
	Ref_591_00591000(const Ref_591_00591000 &other) : p(other.p) { p->AddRef(); }
	~Ref_591_00591000() { p->Release(); }
	Ref_591_00591000 &operator=(const Ref_591_00591000 &other);
	cSC4DynamicParticleEffect *p;
};

#pragma code_seg(".text$00591000")
cSC4DynamicParticleEffect *cSC4EffectsManager::NewDynamicParticleEffect()
{
	if (!unusedDynamicParticleEffects.empty())
	{
		unsigned long index = unusedDynamicParticleEffects.back();
		unusedDynamicParticleEffects.pop_back();
		activeDynamicParticleEffects.push_back(index);
		return dynamicParticleEffects[index];
	}
	cSC4DynamicParticleEffect *effect = new cSC4DynamicParticleEffect;
	effect->Init();
	effect->SetGlobalParams(&globalParams);
	activeDynamicParticleEffects.push_back(dynamicParticleEffects.size());
	reinterpret_cast<std::vector<Ref_591_00591000> &>(dynamicParticleEffects).push_back(Ref_591_00591000(effect));
	return effect;
}
#pragma code_seg()
