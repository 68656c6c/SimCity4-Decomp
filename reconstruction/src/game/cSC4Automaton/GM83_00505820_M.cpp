#include "cSC4Automaton.h"

#pragma code_seg(".text$00505820")
void cSC4Automaton::HandleReachedRouteDestination()
{
    SetAutomataFlag(4, true);
    SetAutomataFlag(0x20, true);
    SendCallbackMessage(5, 0);
    if (!CheckAutomataFlag(0x1000000))
        Remove(false);
}
#pragma code_seg()
