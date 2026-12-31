#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E1A70")
template <> tPropertyDescription<kIntProperties, 12>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 0xc;
	property.name = "kShadowQuality";
	property.value.integer = 2;
	property.field_0x20.integer = 0;
	property.field_0x24.integer = 0;
	gIntProperties.push_back(property);
}
#pragma code_seg()
