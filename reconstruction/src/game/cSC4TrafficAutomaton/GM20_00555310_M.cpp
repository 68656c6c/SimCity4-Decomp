#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$00555310")
bool cSC4TrafficAutomaton::Shutdown()
{
    if (IsInitialized()) {
        SetPath(0, 0, 0, false);
        ClearLookaheadDeque();
    }
    return cSC4Automaton::Shutdown();
}
#pragma code_seg()
