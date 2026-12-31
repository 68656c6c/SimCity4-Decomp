#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007DF5C0")
template <> tPropertyDescription<kBoolProperties, 8>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0x8;
	property.name = "kForceNoAlphaTest";
	property.value = 0;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
