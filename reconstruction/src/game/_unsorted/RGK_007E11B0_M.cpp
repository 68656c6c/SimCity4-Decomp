#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E11B0")
template <> tPropertyDescription<kIntProperties, 2>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 0x2;
	property.name = "kTextureBits";
	property.value.integer = 0x20;
	property.field_0x20.integer = 0;
	property.field_0x24.integer = 0;
	gIntProperties.push_back(property);
}
#pragma code_seg()
