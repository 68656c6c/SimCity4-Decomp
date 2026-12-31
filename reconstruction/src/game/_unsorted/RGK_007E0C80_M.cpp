#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E0C80")
template <> tPropertyDescription<kBoolProperties, 34>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0x22;
	property.name = "kDisplayAlertBorders";
	property.value = 1;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
