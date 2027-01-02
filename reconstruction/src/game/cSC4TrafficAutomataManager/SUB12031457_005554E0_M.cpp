#include <hash_map>
#include "cSC4TrafficAutomataManager.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4TrafficSimulator.h"
#include "cSC4ResponseCurve.h"

// How automata of a network type appear and go away, read from the tuning parameters (0x00512940). The names are ours.
struct tSpawnRecallParameters
{
	float spawnChance;
	float spawnBelow;            // +0x04, share of the wanted number
	float recallChance;          // +0x08
	float recallAbove;           // +0x0c, what may be over the wanted number, as a share of it
	cSC4ResponseCurve wanted;    // +0x10, from the share of the capacity that is used

	tSpawnRecallParameters() : spawnChance(0.2f), spawnBelow(0.5f), recallChance(0.2f), recallAbove(0.5f) {}
};

extern std::hash_map<uint32_t, tSpawnRecallParameters> DAT_00b21d60;
extern const int32_t DAT_00a9c330[];   // the travel type of each path type, -1: none
extern float DAT_00b21d40;             // for buses: 1 / the property 0x8c3e8185, 50 by default
extern float DAT_00b21d38;             // wanted number in driving mode
extern cISC4TrafficSimulator *DAT_00b43da8;

#pragma code_seg(".text$005554E0")
// What one layer wants on a piece of the network.
struct tLayerDensity
{
	int32_t layer;
	float density[4][4];
	float sum;
};

// Spawns or recalls an automaton for the path types 1 and 2 on this piece, by what its layers want together.
void cSC4TrafficAutomataManager::PopulateNetworkOccupant(cISC4NetworkOccupant *occupant, cISC4TrafficNetworkMap::TileInfo *tile, int32_t x, int32_t z, float elapsed)
{
	__declspec(align(8)) tLayerDensity layerDensities[12];
	uint32_t flags = effectManager.GetPopulateFlags(x, z);
	if (flags == 3)
		return;
	float seconds = elapsed * 0.001f;
	int32_t pathType = 1;
	do
	{
		if (DAT_00a9c330[pathType] == -1)
			goto next;
		{
			int32_t networkType = ChooseNetworkTypeForPathType(occupant, pathType);
			if (networkType == -1)
				goto next;
			float *average = trafficNetwork->GetAutosPerSecond(occupant, pathType);
			int automataHere = *reinterpret_cast<uint16_t *>(trafficNetwork->GetAutomataCount(occupant, pathType));
			int layerCount = 0;
			float sum = 0.0f;
			*average = ((float)automataHere * seconds + *average) / (seconds + 1.0f);
			std::list<LayerUpdate>::iterator end = layers.end();
			std::list<LayerUpdate>::iterator it = layers.begin();
			if (it == end)
				goto noLayers;
			{
				tLayerDensity *free = layerDensities;
				do
				{
					if (it->layer != 8 && GetPathTypeForLayer(it->layer) == pathType)
					{
						tLayerDensity *current = free;
						layerCount++;
						int32_t layer = it->layer;
						free = current + 1;
						current->layer = layer;
						float multiplier = GetClockMultiplier(layer);
						if (current->layer == 2)
							multiplier = DAT_00b21d40 * multiplier;
						GetEdgeDensity(occupant, tile, current->layer, multiplier, current->density);
						current->sum = 0.0f;
						for (int from = 0; from < 4; from++)
						{
							for (int to = 0; to < 4; to++)
								current->sum += current->density[from][to];
						}
						sum += current->sum;
					}
					++it;
				}
				while (it != end);
				if (layerCount > 0)
					goto haveLayers;
			}
		noLayers:
			if (!IsDrivingMode())
				goto next;
		haveLayers:
			float capacity = DAT_00b43da8->GetCapacity(DAT_00a9c330[pathType], x, z);
			if (capacity == 0.0f)
				goto next;
			tSpawnRecallParameters *parameters;
			{
				uint32_t key = networkType;
				parameters = &DAT_00b21d60[key];
			}
			float wanted = parameters->wanted.GetOutputValue(sum / capacity);
			if (IsDrivingMode())
				wanted = DAT_00b21d38;
			float now = *average;
			if (now > wanted && !(flags & 2))
			{
				if (wanted != 0.0f)
				{
					if (!(now / wanted > parameters->recallAbove + 1.0f))
						goto next;
				}
				if (random.RandomDoubleUniform() < parameters->recallChance)
					RecallAutomatonFromNetwork(tile, pathType);
				goto next;
			}
			if (!(wanted > 0.0f))
				goto next;
			if (sum > 0.01f == 0)
				goto next;
			if (flags & 1)
				goto next;
			if (!(now / wanted < parameters->spawnBelow))
				goto next;
			if (trafficNetwork->IsIntersection(occupant))
				goto next;
			if (!(random.RandomDoubleUniform() < parameters->spawnChance))
				goto next;
			if (layerCount > 0)
			{
				// a random layer, and then a random way, each by its density
				float left = (float)random.RandomDoubleRangeUniform(0.01f, sum);
				tLayerDensity *current = layerDensities;
				do
				{
					left -= current->sum;
					if (left <= 0.0f)
					{
						float pick = (float)random.RandomDoubleRangeUniform(0.0f, current->sum);
						for (int from = 0; from < 4; from++)
						{
							for (int to = 0; to < 4; to++)
							{
								pick -= current->density[from][to];
								if (pick <= 0.0f)
								{
									SpawnAutomaton(occupant, tile, current->layer, from, to, current->density[from][to]);
									goto spawned;
								}
							}
						}
					}
					else
						current++;
				spawned:;
				}
				while (left > 0.0f);
				goto next;
			}
			if (!IsDrivingMode())
				goto next;
			{
				bool found = false;
				int entryEdge = 0;
				do
				{
					if (found)
						goto next;
					{
						int exitEdge = 0;
						do
						{
							if (occupant->PathConnectionExists(pathType, entryEdge, exitEdge))
								goto connected;
						}
						while (++exitEdge < 4);
						goto nextEdge;
					connected:
						found = true;
						SpawnAutomaton(occupant, tile, 1, entryEdge, exitEdge, 0.0f);
					}
				nextEdge:;
				}
				while (4 > ++entryEdge);
			}
		}
	next:;
	}
	while (!(++pathType >= 3));
}
#pragma code_seg()
