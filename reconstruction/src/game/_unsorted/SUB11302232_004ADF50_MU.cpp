#include "cISC4NetworkOccupant.h"
#include "cISC4PathInfo.h"
#include "cSC4NetworkOccupant.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004ADF50")
void cSC4TrafficNetworkMap::InitializeTunnelPaths()
{
	cSC4NetworkTunnelOccupant *tunnel = 0;
	int count = cellCountZ * cellCountX;
	for (int i = 0; i < count; i++)
	{
		for (TileInfo *tile = tiles[i]; tile; tile = tile->next)
		{
			cISC4NetworkOccupant *occupant = tile->occupant;
			if (occupant && occupant->HasNetworkFlag(0x80000) && occupant->QueryInterface(0x8a4bd52b, reinterpret_cast<void **>(&tunnel)))
			{
				cISC4PathInfo *pathInfo = occupant->GetPathInfo();
				cISC4NetworkOccupant *otherEnd = tunnel->GetOtherEndOccupant();
				if (pathInfo && otherEnd)
					pathInfo->MakeTunnelPaths(occupant, otherEnd);
				occupant->Release();
			}
		}
	}
}
#pragma code_seg()
