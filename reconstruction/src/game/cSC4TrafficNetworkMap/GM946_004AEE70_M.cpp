#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cSC4TrafficNetworkMap.h"

extern uint8_t DAT_00b21c98;   // how many pieces of road to follow
__forceinline const uint32_t &Min_004AEE70(const uint32_t &a, const uint32_t &b) { return b < a ? b : a; }

#pragma code_seg(".text$004AEE70")
// Adds the traffic of the sides of this piece of road that have no network beside them, less the farther it is from the first piece, and goes on
// to the next one.
void cSC4TrafficNetworkMap::WalkNeighborOccupancy(cISC4NetworkOccupant *occupant, uint8_t edge, uint8_t depth, uint16_t &traffic)
{
	if (occupant)
	{
		float weight = (float)((int)depth - 1) / (float)(int)DAT_00b21c98;
		uint8_t entryEdge = (uint8_t)(((int)edge + 2) % 4);
		SC4Rect<int32_t> cells;
		occupant->AsOccupant()->GetBoundingCityCells(cells);
		TileInfo *tile = GetTileInfoAtCell(cells.left, cells.top);
		if (tile)
		{
			uint8_t side = 0;
			uint16_t *sideTraffic = tile->traffic;
			do
			{
				if (!GetTileInfoAtNeighborEdge(occupant, side, false, 0))
				{
					uint32_t limit = 0xffff;
					float sum = (float)(int)*sideTraffic * weight + 12582912.0f;
					uint32_t value = (uint32_t)traffic + (*(int *)&sum - 0x4b400000);
					traffic = *(const uint16_t *)&Min_004AEE70(value, limit);
				}
				side++;
				sideTraffic++;
			} while (side < 4);
			if (depth > 1)
			{
				depth--;
				side = edge;
				do
				{
					TileInfo *neighborTile = GetTileInfoAtNeighborEdge(occupant, side, false, 0);
					if (neighborTile && occupant->PathConnectionExists(0, entryEdge, side))
					{
						cISC4NetworkOccupant *neighbor = neighborTile->occupant;
						if (neighbor)
							WalkNeighborOccupancy(neighbor, side, depth, traffic);
						return;
					}
					side = (uint8_t)(((int)side + 1) % 4);
				} while (side != edge);
			}
		}
	}
}
#pragma code_seg()
