#include "cRZRandom.h"
#include "cSC4TrafficAutomaton.h"

extern char g_b21d78_0054D860[];

#pragma code_seg(".text$0054D860")
bool cSC4TrafficAutomaton::ChooseRandomPath(cISC4NetworkOccupant *occupant, uint32_t key)
{
    bool ok = false;
    if (occupant) {
        cISC4PathInfo *paths = occupant->GetPathInfo();
        if (paths) {
            uint32_t newKey;
            const cISC4PathInfo::tPathPoints *points = paths->GetRandomPathWildcard((key >> 24) & 0xf, (uint8_t)(key >> 8), 0xff, reinterpret_cast<cRZRandomSuper *>(g_b21d78_0054D860), &newKey, 0);
            if (points) { SetPath(occupant, newKey, points, true); ok = true; }
        }
    }
    return ok;
}
#pragma code_seg()
