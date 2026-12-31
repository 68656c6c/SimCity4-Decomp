#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E0F20")
template <> tPropertyDescription<kBoolProperties, 37>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0x25;
	property.name = "kDoAutoZoomAndRotationChanges";
	property.value = 1;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
