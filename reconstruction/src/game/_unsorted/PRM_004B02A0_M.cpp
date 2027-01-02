#include "cISC4NetworkOccupant.h"
#include "cSC4TrafficAutomaton.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B02A0")
bool cSC4TrafficNetworkMap::ExitNetwork(cSC4TrafficAutomaton *automaton, cISC4NetworkOccupant *occupant, uint32_t pathKey)
{
	bool found = false;
	TileInfo *tile;
	if (automaton && occupant)
	{
		tile = GetTileInfoByNetwork(occupant);
		if (tile)
		{
			std::list<cSC4TrafficAutomaton *>::iterator it = tile->automata.begin();
			while (it != tile->automata.end())
			{
				if (*it == automaton)
				{
					it = tile->automata.erase(it);
					int32_t populateLayer = automaton->populateLayer;
					uint16_t *count = GetAutomataCount(occupant, populateLayer, pathKey);
					if (*count > 0)
						--*count;
					count = GetAutomataCount(occupant, (pathKey >> 24) & 0xf);
					if (*count > 0)
						--*count;
					automaton->Release();
					found = true;
				}
				else
					++it;
			}
		}
	}
	return found;
}
#pragma code_seg()
