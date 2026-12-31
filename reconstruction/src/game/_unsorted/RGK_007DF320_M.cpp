#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007DF320")
template <> tPropertyDescription<kBoolProperties, 5>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0x5;
	property.name = "kForcePointSampling";
	property.value = 0;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
