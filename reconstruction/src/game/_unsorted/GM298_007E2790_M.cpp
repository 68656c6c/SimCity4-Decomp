#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E2790")
template <> tPropertyDescription<kFloatProperties, 3>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 3;
	property.name = "kParticleDensity";
	property.value.real = 1.0f;
	property.field_0x20.real = 0;
	property.field_0x24.real = 0;
	gFloatProperties.push_back(property);
}
#pragma code_seg()
