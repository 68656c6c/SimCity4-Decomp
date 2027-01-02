#include "cSC4TrafficAutomaton.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B0000")
uint16_t cSC4TrafficNetworkMap::GetAutomataCountForLane(cISC4NetworkOccupant *occupant, uint32_t pathKey)
{
	uint16_t count = 0;
	TileInfo *tile = GetTileInfoByNetwork(occupant);
	if (tile)
	{
		for (std::list<cSC4TrafficAutomaton *>::iterator it = tile->automata.begin(); it != tile->automata.end(); ++it)
		{
			cSC4TrafficAutomaton *automaton = *it;
			if (!automaton->GetMarkedForRemove() && automaton->GetPathKey() == pathKey)
				count++;
		}
	}
	return count;
}
#pragma code_seg()
