#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E0200")
template <> tPropertyDescription<kBoolProperties, 22>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0x16;
	property.name = "kUseScreenShake";
	property.value = 1;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
