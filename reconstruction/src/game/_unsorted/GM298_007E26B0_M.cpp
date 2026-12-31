#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E26B0")
template <> tPropertyDescription<kFloatProperties, 2>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 2;
	property.name = "kTexBindMaxFree";
	property.value.real = 2.0f;
	property.field_0x20.real = 0;
	property.field_0x24.real = 32.0f;
	gFloatProperties.push_back(property);
}
#pragma code_seg()
