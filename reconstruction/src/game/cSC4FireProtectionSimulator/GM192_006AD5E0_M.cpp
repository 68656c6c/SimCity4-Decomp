#include "cSC4FireProtectionSimulator.h"

#pragma code_seg(".text$006AD5E0")
bool cSC4FireProtectionSimulator::GetOccupantCoverage(cISC4Occupant *pStation, const SC4Percentage &effectiveness, float &distance, float &radius)
{
	ProtectionEffect effect;
	distance = 0.0f;
	radius = 0.0f;
	if (!ProtectionGetStationEffect(pStation, &effect))
		return false;
	radius = effect.radius;
	// The three strengths are converted and compared without a sign here.
	uint32_t strength = (uint32_t)((float)(uint32_t)effect.field_0x14 * effectiveness.value);
	if (strength > (uint32_t)effect.strength)
	{
		distance = 0.0f;
		return true;
	}
	if (strength < (uint32_t)effect.strengthAtEdge)
	{
		distance = effect.radius;
		return true;
	}
	distance = ((float)((uint32_t)effect.strength - strength) * effect.radius) / (float)((uint32_t)effect.strength - (uint32_t)effect.strengthAtEdge);
	return true;
}
#pragma code_seg()
