#include <math.h>
#include "cSC4TrafficAutomaton.h"

extern unsigned char G54DAB0;

#pragma code_seg(".text$0054DAB0")
bool cSC4TrafficAutomaton::CloseEnoughToDispatchDestination() const
{
    const cS3DVector3 &goal = GetDispatchDestination();
    float dx = goal.x - position.x;
    float dy = goal.y - position.y;
    float dz = goal.z - position.z;
    float distance = (float)sqrt(dx * dx + dy * dy + dz * dz);
    if (distance <= (float)(G54DAB0 << 4))
        return true;
    return false;
}
#pragma code_seg()
