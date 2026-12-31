#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E2DB0")
template <> tPropertyDescription<kFloatProperties, 10>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 0xa;
	property.name = "kRenderModelThresholdScroll";
	property.value.real = 40.0f;
	property.field_0x20.real = 0;
	property.field_0x24.real = 0;
	gFloatProperties.push_back(property);
}
#pragma code_seg()
