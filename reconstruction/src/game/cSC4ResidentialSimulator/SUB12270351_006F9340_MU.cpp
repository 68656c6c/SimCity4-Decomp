#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006F9340")
void cSC4ResidentialSimulator::GetOrdinanceModifiers(cISC4Occupant *occupant, std::list<tOrdinanceEffects> &effects,
	float &radius, float &capacity, float &strength)
{
	std::list<tOrdinanceEffects>::iterator i = effects.begin();
	std::list<tOrdinanceEffects>::iterator end = effects.end();
	radius = 1.0f;
	strength = 1.0f;
	capacity = 1.0f;
	for (; i != end; ++i)
	{
		const tOrdinanceEffects &effect = *i;
		radius *= effect.radiusFactor;
		capacity *= effect.capacityFactor;
		strength *= effect.strengthFactor;
	}
}
#pragma code_seg()
