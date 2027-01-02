#include "cSC4EffectsManager.h"

#pragma code_seg(".text$00590EA0")
cSC4GeometrySourcedParticlesEffect *cSC4EffectsManager::NewGeometrySourcedParticlesEffect()
{
	if (!unusedGeometrySourcedParticlesEffects.empty())
	{
		unsigned long index = unusedGeometrySourcedParticlesEffects.back();
		unusedGeometrySourcedParticlesEffects.pop_back();
		activeGeometrySourcedParticlesEffects.push_back(index);
		return geometrySourcedParticlesEffects[index];
	}
	cSC4GeometrySourcedParticlesEffect *effect = new cSC4GeometrySourcedParticlesEffect;
	effect->Init();
	effect->SetGlobalParams(&globalParams);
	activeGeometrySourcedParticlesEffects.push_back(geometrySourcedParticlesEffects.size());
	geometrySourcedParticlesEffects.push_back(cRZAutoRefCount<cSC4GeometrySourcedParticlesEffect>(effect));
	return effect;
}
#pragma code_seg()
