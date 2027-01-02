#include "cSC4TrafficAutomataManager.h"
#include <math.h>
#include "cISC4View3DWin.h"

extern cISC4View3DWin *DAT_00b43dc4;
extern uint32_t DAT_00b21d5c;   // the layers that are switched on, a bit for each

#pragma code_seg(".text$00552000")
__forceinline const int32_t &Max(const int32_t &a, const int32_t &b) { return a < b ? b : a; }

// Puts automata of one layer on the visible part of the network. When the time is over in a layer other than crime, the next
// call goes on one row further in the next column: the rest of this row and the start of the next one are left out.
void cSC4TrafficAutomataManager::PopulateVisibleArea(float elapsed)
{
	bool timedOut = false;
	const SC4Rect<int32_t> &visible = trafficNetwork->GetVisibleCellRect();
	if (layers.empty())
		return;
	if (!DAT_00b21d5c)
		return;
	for (std::list<LayerUpdate>::iterator it = layers.begin(); it != layers.end(); ++it)
		it->elapsed += elapsed;
	int32_t layer;
	if (nextCellX >= 0 && nextCellZ >= 0)
	{
		layer = currentLayer->layer;
		nextCellX = Max(nextCellX, visible.left);
		nextCellZ = Max(nextCellZ, visible.top);
	}
	else
	{
		nextCellX = visible.left;
		nextCellZ = visible.top;
		do
		{
			if (++currentLayer == layers.end())
				currentLayer = layers.begin();
			layer = currentLayer->layer;
			if (layers.size() == 1)
				break;
		}
		while (!((1 << layer) & DAT_00b21d5c));
	}
	{
		// IsLayerVisible(), which stands inline here
		int32_t viewLevel = DAT_00b43dc4->GetCurrentViewLevel();
		bool isVisible;
		switch (layer)
		{
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 7:
		case 8:
		case 9:
		case 10:
			isVisible = viewLevel == 1;
			break;
		case 6:
			isVisible = viewLevel == 2;
			break;
		default:
			goto layerDone;
		}
		if (!isVisible)
			goto layerDone;
	}
	{
		float clockMultiplier = GetClockMultiplier(layer);
		if (fabsf(clockMultiplier) < 0.001f)
			goto layerDone;
		switch (layer)
		{
		case 8:
			timedOut = !PopulateCrimeLayer(clockMultiplier);
			break;
		case 1:
		case 2:
		case 3:
		case 7:
		{
			float milliseconds = 0;
			cRZTimer timer(4);
			timer.Start();
			while (nextCellZ <= visible.bottom && !timedOut)
			{
				while (nextCellX <= visible.right && !timedOut)
				{
					for (cISC4TrafficNetworkMap::TileInfo *tile = trafficNetwork->GetTileInfoAtCell(nextCellX, nextCellZ); tile; tile = tile->next)
						PopulateNetworkOccupant(tile->occupant, tile, nextCellX, nextCellZ, layers.front().elapsed);
					timer.GetElapsedTime(&milliseconds);
					if (milliseconds >= 5.0f)
						timedOut = true;
					++nextCellX;
				}
				if (nextCellX > visible.right)
					nextCellX = visible.left;
				++nextCellZ;
			}
			break;
		}
		default:
		{
			float milliseconds = 0;
			cRZTimer timer(4);
			timer.Start();
			double densityMultiplier = GetEdgeDensityMultiplier(layer);
			while (nextCellZ <= visible.bottom && !timedOut)
			{
				while (nextCellX <= visible.right && !timedOut)
				{
					for (cISC4TrafficNetworkMap::TileInfo *tile = trafficNetwork->GetTileInfoAtCell(nextCellX, nextCellZ); tile; tile = tile->next)
						PopulateNetworkOccupant(tile->occupant, tile, layer, nextCellX, nextCellZ, clockMultiplier, densityMultiplier);
					timer.GetElapsedTime(&milliseconds);
					if (milliseconds >= 5.0f)
						timedOut = true;
					++nextCellX;
				}
				if (nextCellX > visible.right)
					nextCellX = visible.left;
				++nextCellZ;
			}
			timer.Stop();
			break;
		}
		}
		if (timedOut)
			return;
	}
layerDone:
	nextCellX = -1;
	nextCellZ = -1;
	currentLayer->elapsed = 0;
}
#pragma code_seg()
