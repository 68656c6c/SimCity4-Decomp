#include "cSC4EffectsManager.h"
#include <algorithm>
#include "SC4Percentage.h"
#include "SC4RenderPropertyDescriptions.h"
#include "SC4ViewUtilities.h"

// ids of render properties
enum { kRenderParticleEffects = 13, kShowBoundingBoxes = 26, kRenderSnapshot = 28, kUseScreenFlash = 31 };
enum { kMaxParticlesTarget = 5 };
enum { kParticleDensity = 3, kParticleDamping = 4 };

inline cSC4RenderProperties *Properties(SC4DrawContext *context) { return static_cast<cSC4RenderProperties *>(context->field_0x38); }

inline bool IsAlwaysVisible(const cSC4ParticlesDescription *description) { return description->alwaysVisible; }

struct cS3DColor_00593120
{
	float r, g, b, a;
	cS3DColor_00593120(float red, float green, float blue, float alpha) : r(red), g(green), b(blue), a(alpha) {}
};
struct cBoxDrawer_00593120 { void DrawBox(const cS3DBox3 &box, const cS3DColor_00593120 &color); };   // 0x007D5030, a function of the draw context
// The sort is done with the names that the @place line at the end has. An entry is a tDrawPair.
struct tDepthEntry_00593120
{
	tDepthEntry_00593120() {}
	tDepthEntry_00593120(float newDepth, cSC4ParticlesEffect *newEffect) : depth(newDepth), effect(newEffect) {}
	tDepthEntry_00593120(const tDepthEntry_00593120 &other) : depth(other.depth), effect(other.effect) {}
	float depth;
	cSC4ParticlesEffect *effect;
};
struct tDepthLess_00593120 { bool operator()(const tDepthEntry_00593120 &a, const tDepthEntry_00593120 &b) const { return a.depth < b.depth; } };

#pragma code_seg(".text$00593120")
bool cSC4EffectsManager::Update(SC4DrawContext *context)
{
	typedef std::vector<unsigned long>::iterator cIndexIterator;

	if (Properties(context)->boolProperties[kRenderSnapshot].value)
		return true;
	if (showMaps)
		effectMaps->DrawTerrainMaps(context);
	drawList.clear();
	hiddenEffects.clear();

	int axis;
	float direction;
	switch (context->rotation)
	{
	case 0:
		direction = 1.0f;
		axis = 2;
		break;
	case 1:
		direction = -1.0f;
		axis = 0;
		break;
	case 2:
		direction = -1.0f;
		axis = 2;
		break;
	case 3:
		direction = 1.0f;
		axis = 0;
		break;
	}

	{
		for (cIndexIterator it = activeParticlesEffects.begin(); it != activeParticlesEffects.end(); ++it)
		{
			if (particlesEffects[*it]->IsStarted())
			{
				cRZAutoRefCount<cSC4ParticlesEffect> &effect = particlesEffects[*it];
				cS3DBox3 box = effect->BoundingBox();
				if (!IsAlwaysVisible(effect->description) && !static_cast<SC4ViewUtilities *>(renderer->GetViewUtilities())->IsBoundingBoxInViewFrustum(&box.min.x, &box.max.x))
					hiddenEffects.push_back(effect);
				else
				{
					cS3DVector3 position = effect->position;
					drawList.push_back(tDrawPair(direction * position[axis] + effect->description->depthOffset, effect));
				}
			}
		}
	}
	{
		for (cIndexIterator it = activeModelBasedParticlesEffects.begin(); it != activeModelBasedParticlesEffects.end(); ++it)
		{
			if (modelBasedParticlesEffects[*it]->IsStarted())
			{
				cRZAutoRefCount<cSC4ModelBasedParticlesEffect> &effect = modelBasedParticlesEffects[*it];
				cS3DBox3 box = effect->BoundingBox();
				if (!IsAlwaysVisible(effect->description) && !static_cast<SC4ViewUtilities *>(renderer->GetViewUtilities())->IsBoundingBoxInViewFrustum(&box.min.x, &box.max.x))
					hiddenEffects.push_back(effect);
				else
				{
					cS3DVector3 position = effect->position;
					drawList.push_back(tDrawPair(direction * position[axis] + effect->description->depthOffset, effect));
				}
			}
		}
	}
	{
		for (cIndexIterator it = activeGeometrySourcedParticlesEffects.begin(); it != activeGeometrySourcedParticlesEffects.end(); ++it)
		{
			if (geometrySourcedParticlesEffects[*it]->IsStarted())
			{
				cRZAutoRefCount<cSC4GeometrySourcedParticlesEffect> &effect = geometrySourcedParticlesEffects[*it];
				cS3DBox3 box = effect->BoundingBox();
				if (!IsAlwaysVisible(effect->description) && !static_cast<SC4ViewUtilities *>(renderer->GetViewUtilities())->IsBoundingBoxInViewFrustum(&box.min.x, &box.max.x))
					hiddenEffects.push_back(effect);
				else
				{
					cS3DVector3 position = effect->position;
					drawList.push_back(tDrawPair(direction * position[axis] + effect->description->depthOffset, effect));
				}
			}
		}
	}

	{
		float limit = (float)Properties(context)->intProperties[kMaxParticlesTarget].value.integer;
		// through SC4Percentage: with the plain float cl reads the values in another order
		float maxDensity = reinterpret_cast<SC4Percentage &>(Properties(context)->floatProperties[kParticleDensity].value);
		float damping = Properties(context)->floatProperties[kParticleDamping].value.real;
		float count = (float)particleCount;
		if (count > limit)
			globalParams.particleDensity *= (limit * (1.0f - damping)) / count + damping;
		else if (globalParams.particleDensity < maxDensity)
		{
			globalParams.particleDensity *= limit * (1.0f - damping) + count * damping;
			if (globalParams.particleDensity < count * maxDensity)
				globalParams.particleDensity /= count;
			else
				globalParams.particleDensity = maxDensity;
		}
	}
	particleCount = 0;
	std::sort(reinterpret_cast<tDepthEntry_00593120 *>(drawList.begin()), reinterpret_cast<tDepthEntry_00593120 *>(drawList.end()), tDepthLess_00593120());

	if (Properties(context)->boolProperties[kRenderParticleEffects].value)
	{
		for (std::vector<tDrawPair>::iterator it = drawList.begin(); it != drawList.end(); ++it)
		{
			it->effect->Update(pendingTime, context);
			particleCount += it->effect->particleCount;
		}
		for (std::vector<cSC4ParticlesEffect *>::reverse_iterator hidden = hiddenEffects.rbegin(); hidden != hiddenEffects.rend(); ++hidden)
			(*hidden)->Update(pendingTime, 0);
	}
	if (Properties(context)->boolProperties[kShowBoundingBoxes].value)
	{
		for (std::vector<tDrawPair>::iterator it = drawList.begin(); it != drawList.end(); ++it)
			reinterpret_cast<cBoxDrawer_00593120 *>(context)->DrawBox(it->effect->BoundingBox(), cS3DColor_00593120(0.0f, 1.0f, 0.0f, 0.3f));
	}

	visibleDecalCount = 0;
	{
		for (cIndexIterator it = activeDecalEffects.begin(); it != activeDecalEffects.end(); ++it)
		{
			if (decalEffects[*it]->IsStarted())
			{
				decalEffects[*it]->Update(pendingTime);
				++visibleDecalCount;
			}
		}
	}
	visibleEffectCount = drawList.size();
	if (flashRate > 0.0f && Properties(context)->boolProperties[kUseScreenFlash].value)
		DrawScreenFlashes(context, pendingTime);
	if (tintRate > 0.0f)
		UpdateLightingTint(pendingTime);
	DeactivateUnusedVisualEffects();
	pendingTime = 0.0f;
	pendingTicks = 0;
	return true;
}
#pragma code_seg()
// @place 0058F980 ??$__insertion_sort@PAUtDepthEntry_00593120@@UtDepthLess_00593120@@@_STL@@YAXPAUtDepthEntry_00593120@@0UtDepthLess_00593120@@@Z
