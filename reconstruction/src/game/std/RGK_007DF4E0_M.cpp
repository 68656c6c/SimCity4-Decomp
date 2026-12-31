#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007DF4E0")
template <> tPropertyDescription<kBoolProperties, 7>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0x7;
	property.name = "kForceNoAlphaBlend";
	property.value = 0;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
