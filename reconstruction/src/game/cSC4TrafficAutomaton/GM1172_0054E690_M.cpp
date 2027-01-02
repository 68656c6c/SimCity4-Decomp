#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$0054E690")
void cSC4TrafficAutomaton::SetPopulateLayer(int32_t layer)
{
    // The automaton leaves its path and comes back to it, so that it is counted in the new layer.
    cRZAutoRefCount<cISC4NetworkOccupant> occupant(networkOccupant);
    uint32_t key = pathKey;
    SetPath(0, key, 0, true);
    populateLayer = layer;
    SetPath(occupant, key, 0, true);
}
#pragma code_seg()
