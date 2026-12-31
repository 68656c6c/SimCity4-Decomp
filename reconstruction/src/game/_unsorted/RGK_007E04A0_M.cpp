#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E04A0")
template <> tPropertyDescription<kBoolProperties, 25>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0x19;
	property.name = "kUseVertexBuffers";
	property.value = 1;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
