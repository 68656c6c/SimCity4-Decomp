#include "cISC4WeatherSimulator.h"
#include "cSC4FloraSimulator.h"
#include "cSC4StaticFloraData.h"

#pragma code_seg(".text$006B07B0")
uint32_t cSC4FloraSimulator::GetBestFloraTypeForLocation(float x, float z, float &score)
{
	uint32_t bestType = 0;
	float bestScore = 0.0f;
	int moisture = weatherSimulator->GetMoistureType(x, z);
	int elevation = GetElevationIndex(x, z, false);
	int depth = GetElevationIndex(x, z, true);
	std::map<uint32_t, cSC4StaticFloraData *>::iterator end = mFloraDataMap.end();
	for (std::map<uint32_t, cSC4StaticFloraData *>::iterator it = mFloraDataMap.begin(); it != end; ++it)
	{
		cSC4StaticFloraData *data = it->second;
		uint32_t type = it->first;
		if (!(data->flags & 1))
		{
			float typeScore = (float)(int)data->scores[data->isAquatic ? depth : elevation][moisture] * 0.003921569f;
			if (typeScore > bestScore)
			{
				bestScore = typeScore;
				bestType = type;
			}
		}
	}
	score = bestScore;
	return bestType;
}
#pragma code_seg()
