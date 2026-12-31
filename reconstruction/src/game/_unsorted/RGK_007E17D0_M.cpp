#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E17D0")
template <> tPropertyDescription<kIntProperties, 9>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 0x9;
	property.name = "kBackingStoreMaxZoomBuildingsProps";
	property.value.integer = 5;
	property.field_0x20.integer = 0;
	property.field_0x24.integer = 5;
	gIntProperties.push_back(property);
}
#pragma code_seg()
