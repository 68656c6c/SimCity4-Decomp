#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E0E40")
template <> tPropertyDescription<kBoolProperties, 36>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0x24;
	property.name = "kUseViewCleanup";
	property.value = 0;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
