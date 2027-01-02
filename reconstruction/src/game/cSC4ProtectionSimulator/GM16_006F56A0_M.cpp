#include "cSC4ProtectionSimulator.h"

#pragma code_seg(".text$006F56A0")
void __stdcall cSC4ProtectionSimulator::AdjustProtectionEffect(ProtectionEffect *effect, float factor)
{
	effect->radius *= factor;
	effect->strength = (int32_t)(effect->strength * factor);
	effect->strengthAtEdge = (int32_t)(effect->strengthAtEdge * factor);
}
#pragma code_seg()
