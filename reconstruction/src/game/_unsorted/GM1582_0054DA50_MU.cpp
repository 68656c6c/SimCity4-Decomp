#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$0054DA50")
void cSC4TrafficAutomaton::ReturnToDefaultSpeed()
{
    float modifier = GetSpeedModifier();
    float time;
    if (modifier > 0.0f)
    {
        float inverse = 1.0f / modifier; time = inverse * 0.3f;
    }
    else
    {
        time = 0.1f;
    }
    SetSpeed(GetDefaultSpeed(), time);
}
#pragma code_seg()
