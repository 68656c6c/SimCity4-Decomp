#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E1000")
template <> tPropertyDescription<kIntProperties, 0>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 0x0;
	property.name = "kViewOffsetY";
	property.value.integer = 0;
	property.field_0x20.integer = 0;
	property.field_0x24.integer = 0;
	gIntProperties.push_back(property);
}
#pragma code_seg()
