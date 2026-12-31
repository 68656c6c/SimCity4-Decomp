#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E18B0")
template <> tPropertyDescription<kIntProperties, 10>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 0xa;
	property.name = "kBackingStoreMaxZoomTerrain";
	property.value.integer = 5;
	property.field_0x20.integer = 0;
	property.field_0x24.integer = 5;
	gIntProperties.push_back(property);
}
#pragma code_seg()
