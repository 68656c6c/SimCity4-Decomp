#include <list>
#include "cISC4City.h"
#include "cSC4TrafficAutomaton.h"

extern float DAT_00b21c84_00551480;
extern cISC4City *DAT_00b43cec_00551480;

#pragma code_seg(".text$00551480")
// Removes the automata of the same type on this piece of the network, and on the pieces around it down to the given depth.
void cSC4TrafficAutomaton::RemoveSurroundingAutomata(cISC4NetworkOccupant *occupant, int32_t depth)
{
    cISC4TrafficNetworkMap *network = DAT_00b43cec_00551480->GetTrafficNetwork();
    if (occupant == 0)
    {
        occupant = GetNetworkOccupant();
        if (CheckAutomataFlag(0x2000))
        {
            int32_t cellX, cellZ;
            DAT_00b43cec_00551480->PositionToCell(position.x, position.z, cellX, cellZ);
            occupant = network->FindNetworkOccupant(cellX, cellZ);
        }
        if (occupant == 0)
            return;
    }

    cISC4TrafficNetworkMap::TileInfo *tile = network->GetTileInfoByNetwork(occupant);
    if (!tile)
        return;

    for (std::list<cSC4TrafficAutomaton *>::iterator it = tile->automata.begin(); it != tile->automata.end(); ++it)
    {
        cSC4TrafficAutomaton *other = *it;
        if (other != this && !other->CheckAutomataFlag(0x40) && other->CheckAutomataFlag(2) && !other->GetMarkedForRemove()
            && !other->FindState(0x10) && !other->CheckAutomataFlag(0x200000))
        {
            if (other->GetType() == GetType())
            {
                other->Remove(false);
                other->SetOpacity(0.0f, DAT_00b21c84_00551480 * 0.25f);
            }
        }
    }

    if (depth >= 0)
    {
        for (uint8_t edge = 0; edge < 4; ++edge)
        {
            cISC4TrafficNetworkMap::TileInfo *next = network->GetTileInfoAtNeighborEdge(occupant, edge, false, 0);
            if (next)
                RemoveSurroundingAutomata(next->occupant, depth - 1);
        }
    }
}
#pragma code_seg()
