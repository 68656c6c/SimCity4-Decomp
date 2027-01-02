#include "cRZString.h"
#include "cSC4TrafficAutomaton.h"

void FUN_0090f574_00553CF0(void *s, const char *format, ...);

#pragma code_seg(".text$00553CF0")
cRZString &cSC4TrafficAutomaton::GetDebugExtraText() const
{
    static cRZString out;
    cRZString routeText;
    if (!route.empty())
    {
        FUN_0090f574_00553CF0(&routeText, "route: %d, %d", route.front().x, route.front().z);
    }
    {
        cRZString edgeText;
        FUN_0090f574_00553CF0(&edgeText, "edge: %d-%d", (uint8_t)((pathKey >> 8) & 0xff), (uint8_t)(pathKey & 0xff));
        cRZString &base = cSC4Automaton::GetDebugExtraText();
        int32_t layer = populateLayer;
        FUN_0090f574_00553CF0(&out, "layer: %d  lifespan: %d  %s %s %s", layer, GetCellLifespan(), edgeText.ToChar(), routeText.ToChar(), base.ToChar());
    }
    return out;
}
#pragma code_seg()
