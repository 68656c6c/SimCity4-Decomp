#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$0054D830")
bool cSC4TrafficAutomaton::HandleExitNetwork(cISC4NetworkOccupant *occupant, uint32_t pathKey, cISC4Lot *lot, const SC4Rect<int32_t> &cells)
{
    ChooseRandomPath(occupant, pathKey);
    Remove(false);
    return false;
}
#pragma code_seg()
