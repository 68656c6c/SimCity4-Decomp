#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E2250")
template <> tPropertyDescription<kIntProperties, 21>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 21;
	property.name = "kBuildingLoaderSpeed";
	property.value.integer = 1;
	property.field_0x20.integer = 0;
	property.field_0x24.integer = 0;
	gIntProperties.push_back(property);
}
#pragma code_seg()
