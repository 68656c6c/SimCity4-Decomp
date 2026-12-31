#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E1290")
template <> tPropertyDescription<kIntProperties, 3>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 0x3;
	property.name = "kLODOffset";
	property.value.integer = 0;
	property.field_0x20.integer = 0;
	property.field_0x24.integer = 0;
	gIntProperties.push_back(property);
}
#pragma code_seg()
