#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$0054D790")
bool cSC4TrafficAutomaton::Init()
{
    bool ok = true;
    if (!IsInitialized()) {
        ok = cSC4Automaton::Init();
        if (!isInitialized && ok) {
            if (!CheckAutomataFlag(0x4000)) UpdateAttraction();
            if (!CheckAutomataFlag(0x2000)) SnapToPath();
        }
    }
    return ok;
}
#pragma code_seg()
