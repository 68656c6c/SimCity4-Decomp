#include "SC4Point.h"
#include "cISC4NetworkOccupant.h"
#include "cSC4NetworkOccupant.h"
#include "cSC4TrafficNetworkMap.h"

extern const SC4Point<int16_t> DAT_00a8fdc4_004AF7C0[];   // kEdgeDeltas in the Mac build

#pragma code_seg(".text$004AF7C0")
// The tile beside the occupant; behind the mouth of a tunnel it is the one at the other end.
cISC4TrafficNetworkMap::TileInfo *cSC4TrafficNetworkMap::GetTileInfoAtNeighborEdge(cISC4NetworkOccupant *occupant, uint8_t edge, bool onlyConnected, int32_t pathType) const
{
	TileInfo *result = 0;
	if (occupant)
	{
		uint32_t x, z;
		occupant->GetOccupiedCell(x, z);
		TileInfo *tile = SafeGetTileInfoAtCell(x + DAT_00a8fdc4_004AF7C0[edge].x, z + DAT_00a8fdc4_004AF7C0[edge].y);
		if (!tile)
		{
			cSC4NetworkTunnelOccupant *tunnel = 0;
			if (occupant->QueryInterface(0x8a4bd52b, reinterpret_cast<void **>(&tunnel)))
			{
				cISC4NetworkOccupant *otherEnd = tunnel->GetOtherEndOccupant();
				if (otherEnd)
				{
					uint32_t otherX, otherZ;
					otherEnd->GetOccupiedCell(otherX, otherZ);
					bool isOnEdge;
					switch (edge)
					{
					case 0: isOnEdge = otherX < x; break;
					case 1: isOnEdge = otherZ < z; break;
					case 2: isOnEdge = otherX > x; break;
					case 3: isOnEdge = otherZ > z; break;
					default: goto release;
					}
					if (isOnEdge)
						tile = SafeGetTileInfoAtCell(otherX, otherZ);
				}
			release:
				tunnel->Release();
			}
		}
		if (onlyConnected)
		{
			for (; tile; tile = tile->next)
			{
				if (tile->occupant->IsUsable() && occupant->PathConnectionExists(0, 0xff, edge) && tile->occupant->PathConnectionExists(pathType, edge, 0xff))
					break;
			}
			result = tile;
			goto done;
		}
		if (pathType)
		{
			for (; tile; tile = tile->next)
			{
				if (tile->occupant->IsUsable() && tile->occupant->PathConnectionExists(pathType, 0xff, 0xff))
					break;
			}
		}
		result = tile;
		goto done;
	}
done:
	return result;
}
#pragma code_seg()
