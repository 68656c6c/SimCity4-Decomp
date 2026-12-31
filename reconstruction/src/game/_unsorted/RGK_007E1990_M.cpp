#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E1990")
template <> tPropertyDescription<kIntProperties, 11>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 0xb;
	property.name = "kBackingStoreMaxZoomFlora";
	property.value.integer = 5;
	property.field_0x20.integer = 0;
	property.field_0x24.integer = 5;
	gIntProperties.push_back(property);
}
#pragma code_seg()
