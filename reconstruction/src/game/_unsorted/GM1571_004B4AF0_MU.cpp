#include <algorithm>
#include "GameVector.h"
#include "cSC4TrafficNetworkMap.h"

extern float DAT_00b217e4_004B4AF0;

#pragma code_seg(".text$004B4AF0")
float *cSC4TrafficNetworkMap::GetLaneTick(cISC4NetworkOccupant *occupant, int32_t populateLayer, int32_t pathType, uint8_t entryEdge, uint8_t exitEdge)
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
		LaneTickEntry lane((((static_cast<uint32_t>(pathType) << 16) | entryEdge) << 8) | exitEdge, 0.0f);
		std::vector<LaneTickEntry>::iterator it = std::find(lanes.begin(), lanes.end(), lane);
		if (it == lanes.end())
		{
			lanes.push_back(lane);
			it = std::find(lanes.begin(), lanes.end(), lane);
		}
		return &it->laneTick;
	}
	DAT_00b217e4_004B4AF0 = 0.0f;
	return &DAT_00b217e4_004B4AF0;
}
#pragma code_seg()
