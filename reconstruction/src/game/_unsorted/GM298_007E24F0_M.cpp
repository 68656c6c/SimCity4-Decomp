#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E24F0")
template <> tPropertyDescription<kFloatProperties, 0>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 0;
	property.name = "kParticleEffectsLOD";
	property.value.real = 5.0f;
	property.field_0x20.real = 1.0f;
	property.field_0x24.real = 10.0f;
	gFloatProperties.push_back(property);
}
#pragma code_seg()
