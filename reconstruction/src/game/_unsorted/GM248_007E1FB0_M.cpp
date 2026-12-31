#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E1FB0")
template <> tPropertyDescription<kIntProperties, 18>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 18;
	property.name = "kDirtyRectMergeFrames";
	property.value.integer = 4;
	property.field_0x20.integer = 0;
	property.field_0x24.integer = 0;
	gIntProperties.push_back(property);
}
#pragma code_seg()
