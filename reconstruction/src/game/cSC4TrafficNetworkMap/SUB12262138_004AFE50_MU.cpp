#include <algorithm>
#include "cSC4TrafficNetworkMap.h"

inline int RoundToInt_004AFE50(float value)
{
	value += 12582912.0f;
	return reinterpret_cast<int &>(value) - 0x4B400000;
}

extern uint8_t DAT_00b21c98_004AFE50;          // how many pieces of road to follow
extern float DAT_00b21c90_004AFE50;            // smallest and
extern float DAT_00b21c94_004AFE50;            // largest random factor

#pragma code_seg(".text$004AFE50")
// collects the traffic of the four sides and shares it out over the turns
void cSC4TrafficNetworkMap::UpdateNetworkOccupancyInfo(cISC4NetworkOccupant *occupant, TileInfo &tile)
{
	uint32_t total = 0;
	uint8_t side;
	uint16_t *traffic;
	for (side = 0, traffic = tile.traffic; side < 4; side++, traffic++)
	{
		TileInfo *neighbor = GetTileInfoAtNeighborEdge(occupant, side, false, 0);
		if (neighbor)
			WalkNeighborOccupancy(neighbor->occupant, side, DAT_00b21c98_004AFE50, *traffic);
	}
	for (int i = 0; i < 4; i++)
		for (int j = 0; j < 4; j++)
			tile.turns[i][j] = 0;
	for (uint8_t k = 0; k < 4; k++)
		total += tile.traffic[k];
	for (uint8_t from = 0; from < 4; from++)
	{
		if (tile.traffic[from] > 0)
		{
			for (uint8_t to = 0; to < 4; to++)
			{
				if (to != from)
				{
					float share = (float)(tile.traffic[from] * tile.traffic[to] / total);
					tile.turns[from][to] = (uint16_t)std::min<uint32_t>(RoundToInt_004AFE50(random.RandomDoubleRangeUniform(DAT_00b21c90_004AFE50, DAT_00b21c94_004AFE50) * share), 0xffff);
				}
			}
		}
	}
}
#pragma code_seg()
