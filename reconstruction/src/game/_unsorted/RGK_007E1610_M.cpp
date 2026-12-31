#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E1610")
template <> tPropertyDescription<kIntProperties, 7>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 0x7;
	property.name = "kEffectPriorityLevel";
	property.value.integer = 5;
	property.field_0x20.integer = 1;
	property.field_0x24.integer = 5;
	gIntProperties.push_back(property);
}
#pragma code_seg()
