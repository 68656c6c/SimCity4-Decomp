#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007DFF60")
template <> tPropertyDescription<kBoolProperties, 19>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0x13;
	property.name = "kDrawLotFoundations";
	property.value = 1;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
