#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$005559D0")
bool cSC4TrafficAutomaton::SetRouteInfo(const std::deque<tRouteStep> &newRoute, bool begin, bool resume)
{
    if (newRoute.empty()) return false;
    bool ok = true;
    route = newRoute;
    if (!begin || (ok = BeginRoute(resume))) ReturnToDefaultSpeed();
    return ok;
}
#pragma code_seg()
