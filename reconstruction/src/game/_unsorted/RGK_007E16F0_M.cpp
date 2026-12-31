#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E16F0")
template <> tPropertyDescription<kIntProperties, 8>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 0x8;
	property.name = "kBackingStoreMaxZoomAll";
	property.value.integer = 5;
	property.field_0x20.integer = 0;
	property.field_0x24.integer = 5;
	gIntProperties.push_back(property);
}
#pragma code_seg()
