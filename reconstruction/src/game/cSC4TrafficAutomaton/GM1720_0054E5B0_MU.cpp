#include "cSC4TrafficAutomaton.h"
#pragma intrinsic(sqrt)

extern const float DAT_00b0a07c_0054E5B0;

#pragma code_seg(".text$0054E5B0")
void cSC4TrafficAutomaton::SetDestination(const cS3DVector3 &newDestination)
{
    SetAutomataFlag(4, false);
    destination = newDestination;
    cS3DVector3 start = position;
    start.y = destination.y;
    cS3DVector3 offset = destination - start;
    if (offset.Length() > 0.0f)
    {
        direction = offset * (DAT_00b0a07c_0054E5B0 / offset.Length());
        MoveTo(0, &direction);
        return;
    }
    SetAutomataFlag(4, true);
    SendCallbackMessage(4, 0);
}
#pragma code_seg()
