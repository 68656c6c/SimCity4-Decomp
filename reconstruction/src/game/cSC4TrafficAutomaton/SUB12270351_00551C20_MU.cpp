// cSC4TrafficAutomaton: the automaton ahead of this one, on the planned path or on the current and the next tile.
#include "cSC4TrafficAutomaton.h"

extern cISC4TrafficNetworkMap *DAT_00b43d54_00551C20;

#pragma code_seg(".text$00551C20")
cSC4TrafficAutomaton *cSC4TrafficAutomaton::FindLeader()
{
	cSC4TrafficAutomaton *found = 0;
	if (lookahead.size() >= 2)
	{
		for (std::deque<tLookaheadNode>::iterator it = lookahead.begin(); it != lookahead.end() && !found; ++it)
			found = FindLeaderInTile(it->occupant, it->pathKey, 0x0fff00ff, 0x0fffff00);
	}
	else if (networkOccupant)
	{
		cSC4TrafficAutomaton *ahead = FindLeaderInTile(networkOccupant, pathKey, 0x0fff00ff, 0x0fffff00);
		if (!ahead)
		{
			uint8_t exitEdge = (uint8_t)pathKey;
			uint32_t pathType = (pathKey >> 24) & 0xf;
			cISC4TrafficNetworkMap::TileInfo *neighbor = DAT_00b43d54_00551C20->GetTileInfoAtNeighborEdge(networkOccupant, exitEdge, false, pathType);
			if (neighbor)
				return FindLeaderInTile(neighbor->occupant, (((uint8_t)((exitEdge + 2) % 4) | (pathType << 16)) << 8) | 0xff, 0x0f00ff00, 0x0f00ff00);
		}
		return ahead;
	}
	return found;
}
#pragma code_seg()
