#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E1450")
template <> tPropertyDescription<kIntProperties, 5>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 0x5;
	property.name = "kMaxParticlesTarget";
	property.value.integer = 0x2710;
	property.field_0x20.integer = 0;
	property.field_0x24.integer = 0;
	gIntProperties.push_back(property);
}
#pragma code_seg()
