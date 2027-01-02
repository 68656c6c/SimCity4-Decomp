#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$0054EA30")
bool cSC4TrafficAutomaton::ShouldKeepAlive() const
{
    if (cellLifespan > 0 || populateLayer == 7 || populateLayer == 8 || CheckAutomataFlag(0x200000)) return true;
    if (networkOccupant && networkOccupant->IsOfType(2)) return true;
    return false;
}
#pragma code_seg()
