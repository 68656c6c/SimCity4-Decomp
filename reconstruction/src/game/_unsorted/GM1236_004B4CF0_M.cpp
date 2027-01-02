#include <algorithm>
#include "GameVector.h"
#include "cSC4TrafficNetworkMap.h"

extern uint16_t DAT_00b217ec;

#pragma code_seg(".text$004B4CF0")
uint16_t *cSC4TrafficNetworkMap::GetAutomataCount(cISC4NetworkOccupant *occupant, int32_t populateLayer, uint32_t pathKey)
{
	TileInfo *tile = GetTileInfoByNetwork(occupant);
	if (tile)
	{
		uint32_t layer = populateLayer - 1;
		if (layer >= 12)
			layer = 0;
		if (tile->layers.size() <= layer)
			ResizeVectorWithBody(tile->layers, layer + 1, std::vector<LaneTickEntry>());
		std::vector<LaneTickEntry> &lanes = tile->layers[layer];
		LaneTickEntry lane(pathKey & 0xff00ffff, 0.0f);   // all lanes together
		std::vector<LaneTickEntry>::iterator it = std::find(lanes.begin(), lanes.end(), lane);
		if (it == lanes.end())
		{
			lanes.push_back(lane);
			it = std::find(lanes.begin(), lanes.end(), lane);
		}
		return &it->automataCount;
	}
	DAT_00b217ec = 0;
	return &DAT_00b217ec;
}
#pragma code_seg()
