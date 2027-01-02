#include "cSC4TrafficAutomataManager.h"

#pragma code_seg(".text$0054D4A0")
// The traffic of each turn on this piece (TileInfo::turns) as densities. A negative multiplier asks for the way back.
void cSC4TrafficAutomataManager::GetOccupantTripEdgeDensity(cISC4NetworkOccupant *occupant, cISC4TrafficNetworkMap::TileInfo *tile, float multiplier, float (*density)[4])
{
	float scale = GetCommotionMultiplier(occupant, 7);
	if (multiplier >= 0.0f)
	{
		for (int i = 0; i != 4; ++i)
			for (int j = 0; j != 4; ++j)
				density[i][j] = tile->turns[i][j] * scale * multiplier;
	}
	else
	{
		multiplier = -multiplier;
		for (int i = 0; i != 4; ++i)
			for (int j = 0; j != 4; ++j)
				density[i][j] = tile->turns[j][i] * scale * multiplier;
	}
}
#pragma code_seg()
