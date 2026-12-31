#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E2410")
template <> tPropertyDescription<kIntProperties, 23>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 23;
	property.name = "kStringTextureCacheSize";
	property.value.integer = 1024;
	property.field_0x20.integer = 0;
	property.field_0x24.integer = 0;
	gIntProperties.push_back(property);
}
#pragma code_seg()
