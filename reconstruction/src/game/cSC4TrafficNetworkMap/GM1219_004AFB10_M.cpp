#include "cISC4NetworkOccupant.h"
#include "cSC4TrafficAutomaton.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004AFB10")
void cSC4TrafficNetworkMap::ReleaseTileInfo(TileInfo *tile)
{
	if (tile)
	{
		if (tile->occupant)
			tile->occupant->Release();
		for (std::list<cSC4TrafficAutomaton *>::iterator it = tile->automata.begin(); it != tile->automata.end(); ++it)
		{
			if (*it)
				(*it)->Release();
		}
		tile->automata.clear();
	}
}
#pragma code_seg()
