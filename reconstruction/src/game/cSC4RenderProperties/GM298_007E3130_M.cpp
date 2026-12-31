#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E3130")
template <> tPropertyDescription<kFloatProperties, 14>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 0xe;
	property.name = "kOpaqueUIAlphaValue";
	property.value.real = 0.550000011920929f;
	property.field_0x20.real = 0;
	property.field_0x24.real = 0;
	gFloatProperties.push_back(property);
}
#pragma code_seg()
