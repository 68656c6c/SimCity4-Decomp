#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E2330")
template <> tPropertyDescription<kIntProperties, 22>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 22;
	property.name = "kModelLODOffset";
	property.value.integer = 0;
	property.field_0x20.integer = 0;
	property.field_0x24.integer = 0;
	gIntProperties.push_back(property);
}
#pragma code_seg()
