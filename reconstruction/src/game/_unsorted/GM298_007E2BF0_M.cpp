#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E2BF0")
template <> tPropertyDescription<kFloatProperties, 8>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 8;
	property.name = "kDemolishModelThreshold";
	property.value.real = 12.0f;
	property.field_0x20.real = 0;
	property.field_0x24.real = 0;
	gFloatProperties.push_back(property);
}
#pragma code_seg()
