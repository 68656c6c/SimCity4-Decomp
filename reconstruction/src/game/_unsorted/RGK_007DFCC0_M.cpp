#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007DFCC0")
template <> tPropertyDescription<kBoolProperties, 16>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0x10;
	property.name = "kShowUpdateRegions";
	property.value = 0;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
