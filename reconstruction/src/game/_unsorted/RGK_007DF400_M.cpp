#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007DF400")
template <> tPropertyDescription<kBoolProperties, 6>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0x6;
	property.name = "kForceBilinear";
	property.value = 0;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
