#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E0660")
template <> tPropertyDescription<kBoolProperties, 27>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0x1b;
	property.name = "kUseOverlayCulling";
	property.value = 1;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
