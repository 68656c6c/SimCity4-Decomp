#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E2A30")
template <> tPropertyDescription<kFloatProperties, 6>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 6;
	property.name = "kLightingUpdateDelta";
	property.value.real = 9.999999747378752e-05f;
	property.field_0x20.real = 0;
	property.field_0x24.real = 0;
	gFloatProperties.push_back(property);
}
#pragma code_seg()
