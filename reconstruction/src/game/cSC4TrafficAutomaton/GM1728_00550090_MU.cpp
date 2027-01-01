#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$00550090")
bool cSC4TrafficAutomaton::DoStateTick(float elapsed)
{
    if (!states.empty()) {
        switch (states.back()->stateType) {
        case 0xd: return DoStopSignTick(elapsed);
        case 0x1e: return DoStopAtStationTick(elapsed);
        }
    }
    return cSC4Automaton::DoStateTick(elapsed);
}
#pragma code_seg()
