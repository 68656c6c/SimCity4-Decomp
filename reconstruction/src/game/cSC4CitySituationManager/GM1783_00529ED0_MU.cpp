#include <algorithm>
#include "cSC4CitySituationManager.h"
struct A29_00529ED0 { void F46d3a0(int, unsigned char); };
#pragma code_seg(".text$00529ED0")
void cSC4CitySituationManager::EndSituation()
{
    field_0xa9c = 0;
    timeLimit = 0;
    if (field_0xaa0)
    {
        field_0xaa0->Stop(1);
        field_0xaa0 = 0;
    }
    if (activeSituation)
    {
        if (activeAutomaton)
        {
            std::list<tSituationTrack>::iterator it = std::find(situations.begin(), situations.end(), tSituationTrack(activeSituation));
            if (it != situations.end())
            {
                TrackAutomaton(activeAutomaton, (*it).indicator, false);
                (*it).automaton = 0;
            }
        }
        DeactivateSituation();
    }
    if (vehicleView)
        reinterpret_cast<A29_00529ED0 *>(vehicleView)->F46d3a0(4, isCSIVisible);
}
#pragma code_seg()
