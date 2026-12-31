#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E1D10")
template <> tPropertyDescription<kIntProperties, 15>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 15;
	property.name = "kCursorType";
	property.value.integer = 1;
	property.field_0x20.integer = 0;
	property.field_0x24.integer = 0;
	gIntProperties.push_back(property);
}
#pragma code_seg()
