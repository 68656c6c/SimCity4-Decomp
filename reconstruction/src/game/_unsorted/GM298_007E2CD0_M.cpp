#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E2CD0")
template <> tPropertyDescription<kFloatProperties, 9>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 9;
	property.name = "kRenderModelThreshold";
	property.value.real = 6.0f;
	property.field_0x20.real = 0;
	property.field_0x24.real = 0;
	gFloatProperties.push_back(property);
}
#pragma code_seg()
