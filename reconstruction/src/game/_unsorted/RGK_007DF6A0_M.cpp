#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007DF6A0")
template <> tPropertyDescription<kBoolProperties, 9>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0x9;
	property.name = "kRenderShadows";
	property.value = 1;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
