#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E1B50")
template <> tPropertyDescription<kIntProperties, 13>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 0xd;
	property.name = "kMinVehicleZoom";
	property.value.integer = 3;
	property.field_0x20.integer = 0;
	property.field_0x24.integer = 0;
	gIntProperties.push_back(property);
}
#pragma code_seg()
