#include "cSC4TrafficAutomataManager.h"
#include "cISC4NetworkOccupant.h"

#pragma code_seg(".text$00551A50")
// Puts automata of one layer on a piece of the network, for each way over it with traffic that has no connected path
// or comes in over an edge for which IsOffscreenEntryEdge() is true.
void cSC4TrafficAutomataManager::PopulateNetworkOccupant(cISC4NetworkOccupant *occupant, cISC4TrafficNetworkMap::TileInfo *tile, int32_t layer, int32_t x, int32_t z, float clockMultiplier, double densityMultiplier)
{
	if (effectManager.GetPopulateFlags(x, z) & 1)
		return;
	float maxAutosPerSecond = GetMaxAutosPerSecond(layer);
	int32_t pathType = GetPathTypeForLayer(layer);
	float seconds = currentLayer->elapsed * 0.001f;
	float density[4][4];
	GetEdgeDensity(occupant, tile, layer, clockMultiplier, density);
	uint8_t entryEdge = 0;
	do
	{
		bool isOffscreen = IsOffscreenEntryEdge(tile, x, z, entryEdge);
		uint8_t exitEdge = 0;
		do
		{
			float *autosPerSecond = trafficNetwork->GetAutosPerSecond(occupant, layer, pathType, entryEdge, exitEdge);
			uint16_t *count = reinterpret_cast<uint16_t *>(trafficNetwork->GetAutomataCount(occupant, layer, pathType, entryEdge, exitEdge));
			*autosPerSecond = ((float)*count * seconds + *autosPerSecond) / (seconds + 1.0f);
			if (density[entryEdge][exitEdge] > 0.0f)
			{
				if (!occupant->PathConnectionExists(pathType, entryEdge, exitEdge) || isOffscreen)
				{
					double wanted = density[entryEdge][exitEdge] * densityMultiplier;
					if (wanted > maxAutosPerSecond)
						wanted = maxAutosPerSecond;
					MaybeSpawnAutomaton(occupant, tile, layer, currentLayer->elapsed, entryEdge, exitEdge, wanted, density[entryEdge][exitEdge]);
				}
			}
			exitEdge++;
		}
		while (exitEdge < 4);
		entryEdge++;
	}
	while (entryEdge < 4);
}
#pragma code_seg()
