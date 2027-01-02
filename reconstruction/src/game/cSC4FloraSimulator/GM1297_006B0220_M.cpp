#include "cSC4FloraSimulator.h"
#include "cSC4StaticFloraData.h"

#pragma code_seg(".text$006B0220")
void cSC4FloraSimulator::MakeDefaultStaticFloraData(cSC4StaticFloraData *data)
{
	data->adultAge = 730.0f;
	data->seedingAge = 730.0f;
	data->maxSlope = 0.5f;
	data->seedFactor = 0.5f;
	data->type = 0;
	data->nextClusterType = 0;
	data->firstClusterType = 0;
	data->isAquatic = false;
	data->seedingInterval = 365.0f;
	data->seedCount = 2.0f;
	data->seedDistance = 128.0f;
	data->deathAge = 1460.0f;
	data->removalAge = 1560.0f;
	data->minScore = 0.3f;
	data->unknown_0x38 = 1.0f;
	data->unknown_0x3c = 4.0f;
	data->radius = 3.0f;
	data->height = 3.0f;
	data->mergeRadius = 0.0f;
	data->mergeHeight = 0.0f;
	for (int elevation = 0; elevation < 16; elevation++)
	{
		for (int moisture = 0; moisture < 16; moisture++)
		{
			data->scores[elevation][moisture] = 0;
			if (elevation >= 5 && elevation <= 12 && moisture >= 5 && moisture <= 12)
				data->scores[elevation][moisture] = 153;
		}
	}
	data->unknown_0x150 = 0;
}
