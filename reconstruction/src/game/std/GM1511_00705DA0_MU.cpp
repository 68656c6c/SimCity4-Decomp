#include "cISC4LotConfiguration.h"
#include "cSC4TractDeveloper.h"

#pragma code_seg(".text$00705DA0")
// False if a side on which the configuration needs a road has none.
bool cSC4TractDeveloper::TestForCornerLot(cISC4LotConfiguration *lotConfiguration, CandidateLot *candidate)
{
	std::vector<bool> requiredRoads;
	lotConfiguration->GetRequiredRoads(requiredRoads);
	for (int i = 0; i <= 3; i++)
	{
		if (requiredRoads[i])
		{
			int32_t side = candidate->facing + i + 1;
			while (side < 0)
				side += 4;
			while (side > 3)
				side -= 4;
			if (candidate->avenues[side] == 0 && candidate->roads[side] == 0 && candidate->streets[side] == 0)
				return false;
		}
	}
	return true;
}
#pragma code_seg()
