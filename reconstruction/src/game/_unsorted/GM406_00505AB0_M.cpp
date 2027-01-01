#include "cSC4Automaton.h"

extern float DAT_00b09964, DAT_00a81054, DAT_00a81228;

#pragma code_seg(".text$00505AB0")
float cSC4Automaton::GetSpeedModifier() const
{
    if (CheckAutomataFlag(0x80)) {
        if (DAT_00b09964 > DAT_00a81054) return DAT_00a81228;
        return DAT_00a81054;
    }
    return DAT_00b09964;
}
#pragma code_seg()
