#include <math.h>
#include "cS3DVector3.h"
#include "cISC4Occupant.h"
#include "cSC4ResidentialSimulator.h"

inline int RoundToInt_006F8F60(const float &value)
{
	float shifted = value + 12582912.0f;
	return *(int *)&shifted - 0x4B400000;
}

#pragma code_seg(".text$006F8F60")
int32_t cSC4ResidentialSimulator::GetPopulationServed(cISC4Occupant *occupant, float radius, uint32_t capacity, cSC4ResponseCurve &ageCurve, cSC4ResponseCurve &wealthCurve,
	cSC4ResponseCurve &distanceCurve, std::list<tOrdinanceEffects> &effects, cISC4SimGrid<uint8_t> *coverage, uint32_t tractCount,
	std::list<SC4Point<uint32_t> > &tracts, cISC4SimGrid<float> *grades)
{
	float served = 0.0f;
	uint32_t capacityPerCell = capacity / tractCount;
	if (radius <= 0.0f)
		return 0;
	std::list<SC4Point<uint32_t> >::iterator cell = tracts.begin(), end = tracts.end();
	cS3DVector3 position;
	occupant->GetPosition(&position);
	int32_t centerX, centerZ;
	populationGrids[0]->PositionToTract(position.x, position.z, centerX, centerZ);
	while (cell != end)
	{
		uint32_t x = cell->x;
		uint32_t z = cell->y;
		if (!coverage->GetTractValue(x, z))
		{
			++cell;
			continue;
		}
		uint32_t dx = centerX - x;
		uint32_t dz = centerZ - z;
		float distance = sqrtf((float)dx * dx + dz * dz) / radius * 100.0f;
		float distanceFactor = distanceCurve.GetOutputValue(distance) * 0.01f;
		uint8_t age = averageAgeMap->GetTractValue(x, z);
		float ageFactor = ageCurve.GetOutputValue(age) * 0.01f;
		for (std::list<tOrdinanceEffects>::iterator effect = effects.begin(), last = effects.end(); effect != last; ++effect)
		{
			distanceFactor = effect->distanceCurve.GetOutputValue(distance) * distanceFactor * 0.01f;
			ageFactor = effect->ageCurve.GetOutputValue(age) * ageFactor * 0.01f;
		}
		for (int wealth = 0; wealth < 3; ++wealth)
		{
			float population = populationGrids[wealth]->GetTractValue(x, z);
			population = (float)capacityPerCell / coverage->GetTractValue(x, z) * population;
			float wealthFactor = wealthCurve.GetOutputValue((float)wealth) * 0.01f;
			served += wealthFactor * population * ageFactor * distanceFactor;
		}
		++cell;
	}
	return RoundToInt_006F8F60(served);
}
#pragma code_seg()
