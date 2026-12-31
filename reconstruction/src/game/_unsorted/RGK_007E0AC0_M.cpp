#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E0AC0")
template <> tPropertyDescription<kBoolProperties, 32>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0x20;
	property.name = "kRenderAutomata";
	property.value = 1;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
