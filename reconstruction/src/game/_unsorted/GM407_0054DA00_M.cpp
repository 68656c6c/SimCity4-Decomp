#include "cSC4TrafficAutomaton.h"

extern const float K54a, K54b, K54c;

#pragma code_seg(".text$0054DA00")
void cSC4TrafficAutomaton::SlowDownForStopLight()
{
    float modifier = GetSpeedModifier();
    float time;
    if (modifier > K54a) time = K54b / modifier * K54c; else time = 0.1f;
    SetSpeed(0.0f, time);
}
#pragma code_seg()
