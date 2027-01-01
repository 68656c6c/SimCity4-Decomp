#include "cRZRandom.h"
#include "cSC4Automaton.h"

extern cRZRandomSuper DAT_00b21d78;
#pragma code_seg(".text$00505780")
void cSC4Automaton::SetSpeedFromBehaviorTemplate(const tBehaviorTemplate *behavior)
{
    float newSpeed = defaultSpeed;
    int32_t low = behavior->speedLow;
    if (low > 0) {
        int32_t high = behavior->speedHigh;
        if (high > 0) {
            if (low != high) newSpeed = (float)DAT_00b21d78.RandomSint32RangeUniform(low, high) * 0.0002777778f;
            else newSpeed = (float)low * 0.0002777778f;
        }
    }
    if (behavior->speedFactorLow != behavior->speedFactorHigh) newSpeed = (float)DAT_00b21d78.RandomDoubleRangeUniform(behavior->speedFactorLow, behavior->speedFactorHigh) * newSpeed;
    else newSpeed = newSpeed * behavior->speedFactorLow;
    SetSpeed(newSpeed, behavior->speedChangeTime);
}
#pragma code_seg()
