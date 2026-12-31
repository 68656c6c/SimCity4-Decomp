#include "SC4RenderPropertyDescriptions.h"
#pragma code_seg(".text$007DFA20")
template <> tPropertyDescription<kBoolProperties, 13>::tPropertyDescription()
{
	tBoolProperty property;
	property.id = 0xd;
	property.name = "kRenderParticleEffects";
	property.value = 1;
	property.field_0x1d = 0;
	property.field_0x1e = 0;
	gBoolProperties.push_back(property);
}
#pragma code_seg()
