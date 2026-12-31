#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E25D0")
template <> tPropertyDescription<kFloatProperties, 1>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 1;
	property.name = "kSplatTextureScale";
	property.value.real = 50.0f;
	property.field_0x20.real = 1.0f;
	property.field_0x24.real = 128.0f;
	gFloatProperties.push_back(property);
}
#pragma code_seg()
