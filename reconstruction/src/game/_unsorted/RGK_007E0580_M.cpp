#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E0580")
template <> tPropertyDescription<kBoolProperties, 26>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0x1a;
	property.name = "kShowBoundingBoxes";
	property.value = 0;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
