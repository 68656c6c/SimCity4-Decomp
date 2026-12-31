#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007DF940")
template <> tPropertyDescription<kBoolProperties, 12>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0xc;
	property.name = "kForceDebugTexture";
	property.value = 0;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
