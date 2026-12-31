#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E2170")
template <> tPropertyDescription<kIntProperties, 20>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 20;
	property.name = "kBuildingVariety";
	property.value.integer = 2;
	property.field_0x20.integer = 0;
	property.field_0x24.integer = 0;
	gIntProperties.push_back(property);
}
#pragma code_seg()
