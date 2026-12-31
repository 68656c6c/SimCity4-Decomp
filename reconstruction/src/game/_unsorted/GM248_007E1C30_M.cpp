#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E1C30")
template <> tPropertyDescription<kIntProperties, 14>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 14;
	property.name = "kMinPedZoom";
	property.value.integer = 4;
	property.field_0x20.integer = 0;
	property.field_0x24.integer = 0;
	gIntProperties.push_back(property);
}
#pragma code_seg()
