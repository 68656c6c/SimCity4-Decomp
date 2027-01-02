#include "cS3DVector3.h"
#include "cSC4FloraSimulator.h"
#include "cSC4StaticFloraData.h"

// The type is copied for the search, as if the map had signed keys.
typedef std::map<int, cSC4StaticFloraData *> tFloraDataMap;

#pragma code_seg(".text$006B0980")
bool cSC4FloraSimulator::DropSeed(uint32_t type, float x, float z)
{
	tFloraDataMap &floraDataMap = reinterpret_cast<tFloraDataMap &>(mFloraDataMap);
	bool isGrowing = false;
	if (LocationIsOKForNewFlora(type, x, z, 0))
	{
		std::map<int, cSC4StaticFloraData *>::iterator it = floraDataMap.find(type);
		cSC4StaticFloraData *data = it != floraDataMap.end() ? it->second : 0;
		float score = GetPropagationScoreForFlora(type, x, z);
		float minScore = data->minScore;
		if (score >= minScore)
		{
			float seedFactor = data->seedFactor;
			if ((score - minScore) * random.RandomDoubleUniform() < (1.0f - minScore) * seedFactor)
			{
				cS3DVector3 position;
				position.x = x;
				position.y = 0.0f;
				position.z = z;
				AddNewFloraOccupant(type, &position.x, false);
				isGrowing = true;
			}
		}
	}
	return isGrowing;
}
#pragma code_seg()
