#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E0900")
template <> tPropertyDescription<kBoolProperties, 30>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0x1e;
	property.name = "kNoPartialBackingStoreCopies";
	property.value = 0;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
