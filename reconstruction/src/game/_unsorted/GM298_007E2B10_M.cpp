#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E2B10")
template <> tPropertyDescription<kFloatProperties, 7>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 7;
	property.name = "kShadowModelThreshold";
	property.value.real = 12.0f;
	property.field_0x20.real = 0;
	property.field_0x24.real = 0;
	gFloatProperties.push_back(property);
}
#pragma code_seg()
