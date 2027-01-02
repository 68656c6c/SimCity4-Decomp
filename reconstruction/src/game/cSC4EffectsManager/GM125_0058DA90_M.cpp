#include "cSC4EffectsManager.h"
#include "cIGZString.h"

extern char DAT_00a9f108[];   // "Active effects: N/%d A/%d F/%d T/%d, decals: N/%d A/%d F/%d, particle systems: N/%d A/%d F/%d, total particles: %d, density: %f\n"

#pragma code_seg(".text$0058DA90")
void cSC4EffectsManager::GetStatsString(cIGZString &stats)
{
	stats.Sprintf(DAT_00a9f108, playingEffectCount, activeVisualEffects.size(), unusedVisualEffects.size(), visualEffects.size(),
		visibleDecalCount, activeDecalEffects.size(), unusedDecalEffects.size(), visibleEffectCount,
		activeParticlesEffects.size() + activeModelBasedParticlesEffects.size() + activeGeometrySourcedParticlesEffects.size(),
		unusedParticlesEffects.size() + unusedModelBasedParticlesEffects.size() + unusedGeometrySourcedParticlesEffects.size(),
		particleCount, globalParams.particleDensity);
}
#pragma code_seg()
