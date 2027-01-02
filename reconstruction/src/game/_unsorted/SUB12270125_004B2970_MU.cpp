// flags: game
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B2970")
float *cSC4TrafficNetworkMap::GetAutosPerSecond(cISC4NetworkOccupant *occupant, int32_t pathType)
{
	TileInfo *tile = GetTileInfoByNetwork(occupant);
	if (tile)
	{
		for (std::vector<FrequencyEntry>::iterator it = tile->pathTypes.begin(); it != tile->pathTypes.end(); ++it)
			if (it->pathType == pathType)
				return &it->autosPerSecond;
	}
	tile->pathTypes.push_back(FrequencyEntry(pathType));
	return &tile->pathTypes.back().autosPerSecond;
}
#pragma code_seg()
