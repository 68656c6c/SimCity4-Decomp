#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E3050")
template <> tPropertyDescription<kFloatProperties, 13>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 0xd;
	property.name = "kMaxPedPct";
	property.value.real = 1.0f;
	property.field_0x20.real = 0;
	property.field_0x24.real = 0;
	gFloatProperties.push_back(property);
}
#pragma code_seg()
