#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$0054EB20")
void cSC4TrafficAutomaton::SetDetectCollisions(bool value)
{
    if (value != GetDetectCollisions())
    {
        SetAutomataFlag(8, value);
        if (value)
            leader = FindLeader();
        RecalculateLeaders();
    }
}
#pragma code_seg()
