#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007DF860")
template <> tPropertyDescription<kBoolProperties, 11>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0xb;
	property.name = "kUseSecondStage";
	property.value = 1;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
