#include "cSC4EffectsManager.h"
#include "SC4RenderPropertyDescriptions.h"

extern cSC4RenderProperties *g_App_590BC0_00590BC0;

enum { kUseVertexBuffers = 25 };   // id of a render property

// The list of effects grows by _M_insert_overflow() at 0x0058FF70. The name files have it for the vector of this type, so the source keeps the type for that call.
struct ObjRef_590BC0_00590BC0
{
	ObjRef_590BC0_00590BC0(cSC4ParticlesEffect *newEffect) : p(newEffect) { p->AddRef(); }
	ObjRef_590BC0_00590BC0(const ObjRef_590BC0_00590BC0 &other) : p(other.p) { p->AddRef(); }
	~ObjRef_590BC0_00590BC0() { p->Release(); }
	ObjRef_590BC0_00590BC0 &operator=(const ObjRef_590BC0_00590BC0 &other);
	cSC4ParticlesEffect *p;
};

#pragma code_seg(".text$00590BC0")
cSC4ParticlesEffect *cSC4EffectsManager::NewParticlesEffect()
{
	if (!unusedParticlesEffects.empty())
	{
		unsigned long index = unusedParticlesEffects.back();
		unusedParticlesEffects.pop_back();
		activeParticlesEffects.push_back(index);
		return particlesEffects[index];
	}
	cSC4ParticlesEffect *effect = new cSC4ParticlesEffect;
	effect->Init();
	effect->SetGlobalParams(&globalParams);
	if (g_App_590BC0_00590BC0->boolProperties[kUseVertexBuffers].value && vertexBufferExtension)
		effect->SetVertexBufferExtension(vertexBufferExtension);
	activeParticlesEffects.push_back(particlesEffects.size());
	reinterpret_cast<std::vector<ObjRef_590BC0_00590BC0> &>(particlesEffects).push_back(ObjRef_590BC0_00590BC0(effect));
	return effect;
}
#pragma code_seg()
