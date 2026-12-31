#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007DFB00")
template <> tPropertyDescription<kBoolProperties, 14>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0xe;
	property.name = "kRenderFloraShadows";
	property.value = 1;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
