#include "cISC4WeatherSimulator.h"
#include "cSC4FloraSimulator.h"
#include "cSC4StaticFloraData.h"

extern const float gNoScore_00A81054;   // 0.0

#pragma code_seg(".text$006B0900")
// How well the flora type grows at a place, 0 to 1. 0 for an unknown type.
float cSC4FloraSimulator::GetPropagationScoreForFlora(uint32_t type, float x, float z)
{
	std::map<uint32_t, cSC4StaticFloraData *>::iterator it = mFloraDataMap.find(type);
	if (it != mFloraDataMap.end())
	{
		const cSC4StaticFloraData *data = it->second;
		int moisture = weatherSimulator->GetMoistureType(x, z);
		int elevation = GetElevationIndex(x, z, data->isAquatic);
		float score = data->scores[elevation][moisture] / 255.0f;
		return score;
	}
	return gNoScore_00A81054;
}
#pragma code_seg()
