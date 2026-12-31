#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E2E90")
template <> tPropertyDescription<kFloatProperties, 11>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 0xb;
	property.name = "kParticleSizeThreshold";
	property.value.real = 300.0f;
	property.field_0x20.real = 0;
	property.field_0x24.real = 0;
	gFloatProperties.push_back(property);
}
#pragma code_seg()
