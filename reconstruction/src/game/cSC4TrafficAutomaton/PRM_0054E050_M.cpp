#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$0054E050")
bool cSC4TrafficAutomaton::DoAnimationTick(uint32_t, float elapsed)
{
    bool moved = true;
    if (speed.elapsed < speed.duration)
    {
        speed.elapsed = elapsed * 0.001f + speed.elapsed;
        if (speed.elapsed >= speed.duration)
        {
            speed.elapsed = 0;
            speed.duration = 0;
            speed.start = speed.target;
        }
    }
    UpdateOpacity(elapsed);
    UpdateAnimation(elapsed);
    if (GetSelfControlling() && !DoStateTick(elapsed))
    {
        if (!GetReachedDestination())
        {
            if (!CheckAutomataFlag(0x2000) && networkOccupant && pathInfo && path)
            {
                moved = DoPathTick(elapsed);
            }
            else
            {
                moved = DoStraightLineTick(elapsed);
            }
        }
        if (GetReachedDestination() && !GetMarkedForRemove() && !ChooseNewDestination())
        {
            Remove(false);
        }
        UpdateAttraction();
    }
    SendCallbackMessage(0, 0);
    return moved;
}
#pragma code_seg()
