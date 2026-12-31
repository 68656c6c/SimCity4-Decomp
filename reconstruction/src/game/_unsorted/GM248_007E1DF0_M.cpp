#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E1DF0")
template <> tPropertyDescription<kIntProperties, 16>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 16;
	property.name = "kDepthOffset";
	property.value.integer = 2;
	property.field_0x20.integer = 0;
	property.field_0x24.integer = 0;
	gIntProperties.push_back(property);
}
#pragma code_seg()
