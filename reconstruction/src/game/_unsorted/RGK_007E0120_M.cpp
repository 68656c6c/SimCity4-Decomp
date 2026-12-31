#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E0120")
template <> tPropertyDescription<kBoolProperties, 21>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0x15;
	property.name = "kForceTextureRepeat";
	property.value = 0;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
