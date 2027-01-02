#include "cSC4EffectsManager.h"
#include "cIGZFramework.h"
#include "cIGZGDriver.h"
#include "cIGZGraphicSystem2.h"
#include "cIS3DTextureBindingFactory.h"
#include "SC4RenderPropertyDescriptions.h"
#include "SC4ViewUtilities.h"

extern cSC4RenderProperties *gProperties_00593E10;               // 0x00B43CC4
extern SC4ViewUtilities *gViewUtilities_00593E10;             // 0x00B43DD8
extern int gSimulator_00593E10;                      // 0x00B43D5C, as a number: there is a simulator only in a city
extern cIGZGraphicSystem2 *gGraphicSystem_00593E10;           // 0x00B43CA0
cIGZFramework *RZGetFramework();                 // 0x008793EC

// ids of render properties
enum { kRenderWaterEffects = 3, kRenderCloudsAndFog = 4, kRenderUI = 23, kUseVertexBuffers = 25 };
enum { kTextureBits = 2, kLODOffset = 3, kParticleLODOffset = 6, kEffectPriorityLevel = 7 };
enum { kTexBindMaxFree = 2, kParticleDensity = 3, kParticleScale = 5, kParticleSizeThreshold = 11 };

struct cTextureFactoryPtr_00593E10 { cIS3DTextureBindingFactory *pointer; cTextureFactoryPtr_00593E10() : pointer(0) {} ~cTextureFactoryPtr_00593E10(); };   // dtor 0x004495C0

template <class T> inline cRZAutoRefCount<T> QueryAs_00593E10(cIGZUnknown *object, unsigned iid)
{
	cRZAutoRefCount<T> result;
	object->QueryInterface(iid, reinterpret_cast<void **>(&result.p));
	return result;
}
inline void Clear_00593E10(cRZAutoRefCount<cISC4VisualEffect> &effect)
{
	if (effect.p)
	{
		cISC4VisualEffect *old = effect.p;
		effect.p = 0;
		old->Release();
	}
}

#pragma code_seg(".text$00593E10")
void cSC4EffectsManager::DoRenderPropertiesChanged()
{
	int oldLevel = effectPriorityLevel;
	cSC4RenderProperties *properties = gProperties_00593E10;
	globalParams.particleDensity = properties->floatProperties[kParticleDensity].value.real;
	globalParams.particleScale = properties->floatProperties[kParticleScale].value.real;
	globalParams.particleSizeThreshold = properties->floatProperties[kParticleSizeThreshold].value.real * gViewUtilities_00593E10->pixelSize;
	lodBias = properties->intProperties[kParticleLODOffset].value.integer;
	effectPriorityLevel = properties->intProperties[kEffectPriorityLevel].value.integer;
	gGraphicSystem_00593E10->SetEnableRenderToScreen(properties->boolProperties[kRenderUI].value);
	cRZAutoRefCount<cIGZGDriverVertexBufferExtension> extension = QueryAs_00593E10<cIGZGDriverVertexBufferExtension>(
		static_cast<SC4DrawContext *>(renderer->GetDrawContext())->driver, 0x9cd86f9);
	if (properties->boolProperties[kUseVertexBuffers].value && extension)
	{
		for (unsigned i = 0; i < particlesEffects.size(); ++i)
			particlesEffects[i]->SetVertexBufferExtension(extension);
	}
	else
	{
		for (unsigned i = 0; i < particlesEffects.size(); ++i)
			particlesEffects[i]->SetVertexBufferExtension(0);
	}
	cTextureFactoryPtr_00593E10 textures;
	cIGZFramework *framework = RZGetFramework();
	if (framework)
		framework->GetSystemService(0x1ac0e11a, 0xfac0e219, reinterpret_cast<void **>(&textures.pointer));
	textures.pointer->SetFreePoolMax((int)(properties->floatProperties[kTexBindMaxFree].value.real * 1000000.0));
	textures.pointer->SetLodOffset(properties->intProperties[kLODOffset].value.integer);
	textures.pointer->SetInternalTextureBitDepth(properties->intProperties[kTextureBits].value.integer);
	bool water = properties->boolProperties[kRenderWaterEffects].value;
	bool atmosphere = properties->boolProperties[kRenderCloudsAndFog].value;
	if (oldLevel != effectPriorityLevel)
	{
		oldLevel = effectPriorityLevel;
		reloading = true;
		UpdateActiveVisualEffects();
		reloading = false;
	}
	if (gSimulator_00593E10)
	{
		if (atmosphericEffect && (!atmosphere || oldLevel != effectPriorityLevel))
		{
			atmosphericEffect->Stop(1);
			Clear_00593E10(atmosphericEffect);
		}
		if (atmosphere && !atmosphericEffect)
		{
			if (CreateVisualEffect("atmospheric_effects", reinterpret_cast<cISC4VisualEffect **>(atmosphericEffect.AsPPVoid())))
				atmosphericEffect->Start(0);
		}
		if (waterEffect && (!water || oldLevel != effectPriorityLevel))
		{
			waterEffect->Stop(1);
			Clear_00593E10(waterEffect);
		}
		if (water && !waterEffect)
		{
			if (CreateVisualEffect("water_effects", reinterpret_cast<cISC4VisualEffect **>(waterEffect.AsPPVoid())))
				waterEffect->Start(0);
		}
	}
	renderer->ForceFullRedraw();
}
#pragma code_seg()
