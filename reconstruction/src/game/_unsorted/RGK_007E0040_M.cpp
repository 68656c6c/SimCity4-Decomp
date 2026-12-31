#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E0040")
template <> tPropertyDescription<kBoolProperties, 20>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0x14;
	property.name = "kDrawLotWalls";
	property.value = 1;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
