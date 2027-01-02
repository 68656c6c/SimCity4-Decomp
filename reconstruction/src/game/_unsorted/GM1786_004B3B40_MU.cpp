#include "cSC4TrafficNetworkMap.h"

void __cdecl Free4B3_004B3B40(void *);   // 0x5E5620

#pragma code_seg(".text$004B3B40")
void cSC4TrafficNetworkMap::ClearNetworkTileInfo()
{
	int count = cellCountZ * cellCountX;
	for (int i = 0; i < count; i++)
	{
		TileInfo *tile = tiles[i];
		while (tile)
		{
			TileInfo *released = tile;
			ReleaseTileInfo(released);
			tile = tile->next;
			delete released;
		}
	}
	Free4B3_004B3B40(tiles);
	tiles = 0;
}
#pragma code_seg()
