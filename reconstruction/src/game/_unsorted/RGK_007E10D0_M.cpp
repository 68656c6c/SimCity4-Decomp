#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E10D0")
template <> tPropertyDescription<kIntProperties, 1>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 0x1;
	property.name = "kViewOffsetX";
	property.value.integer = 0;
	property.field_0x20.integer = 0;
	property.field_0x24.integer = 0;
	gIntProperties.push_back(property);
}
#pragma code_seg()
