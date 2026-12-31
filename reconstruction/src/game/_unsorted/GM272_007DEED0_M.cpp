#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007DEED0")
template <> tPropertyDescription<kBoolProperties, 0>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0x0;
	property.name = "kForceSoftwareDriver";
	property.value = 0;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
