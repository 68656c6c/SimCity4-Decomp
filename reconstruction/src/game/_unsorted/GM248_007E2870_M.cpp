#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007E2870")
template <> tPropertyDescription<kFloatProperties, 4>::tPropertyDescription()
{
	tNumberProperty property;
	property.id = 4;
	property.name = "kParticleDamping";
	property.value.real = 0;
	property.field_0x20.real = 0;
	property.field_0x24.real = 0;
	gFloatProperties.push_back(property);
}
#pragma code_seg()
