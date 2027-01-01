#include "cSC4TrafficAutomaton.h"

extern const float DAT_00a81054;

#pragma code_seg(".text$0054E3D0")
bool cSC4TrafficAutomaton::DoStopAtStationTick(float elapsed)
{
    if (speed.GetCurrent() > DAT_00a81054) DoPathTick(elapsed);
    cSC4Automaton::DoStateTick(elapsed);
    return true;
}
#pragma code_seg()
