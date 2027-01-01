#include <vector>
#include "cISC4AutomataManager.h"
#include "cSC4CitySituationManager.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

struct cCityInfo_00525130 { V64 V16 V4 V4 V4 V1 virtual int vfn_0x174(); };
extern cCityInfo_00525130 *DAT_00b43cec_00525130;
#pragma code_seg(".text$00525130")
void cSC4CitySituationManager::UpdatePursuit(float dt)
{
    if (activeSituation && activeAutomaton && activeSituation->HasEvadeList())
    {
        pursuitTime += dt;
        if (pursuitTime >= 5000.0f)
        {
            pursuitTime = 0;
            cRZAutoRefCount<cISC4Automaton> target;
            if (activeSituation->CheckSituationFlag(0x80))
                target = GetTargetAsAutomaton();
            else
                target = activeAutomaton;
            if (target)
            {
                std::vector<uint32_t> *types = activeSituation->GetEvadeList();
                float radius = activeSituation->GetMaxTargetDistance();
                if (radius < 16.0f)
                    radius = (float)(DAT_00b43cec_00525130->vfn_0x174() * 16) * 0.5f;
                for (std::vector<cISC4AutomataManager *>::iterator it = automataManagers.begin(); it != automataManagers.end(); ++it)
                {
                    cRZAutoRefCount<cISC4AutomataManager> manager(*it);
                    for (std::vector<uint32_t>::iterator type = types->begin(); type != types->end(); ++type)
                    {
                        if (manager->CanCreateGroup(*type))
                            manager->ChaseAutomaton(*type, radius, target, true);
                    }
                }
            }
        }
    }
}
#pragma code_seg()
