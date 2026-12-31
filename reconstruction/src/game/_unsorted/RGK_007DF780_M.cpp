#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007DF780")
template <> tPropertyDescription<kBoolProperties, 10>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0xa;
	property.name = "kRenderDecals";
	property.value = 1;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
