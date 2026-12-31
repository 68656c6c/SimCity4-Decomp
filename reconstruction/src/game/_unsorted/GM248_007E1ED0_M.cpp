#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E1ED0")
template <> tPropertyDescription<kIntProperties, 17>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 17;
	property.name = "kDebugTexture";
	property.value.integer = 0;
	property.field_0x20.integer = 0;
	property.field_0x24.integer = 0;
	gIntProperties.push_back(property);
}
#pragma code_seg()
