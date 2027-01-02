#include "cISC4City.h"
#include "cSC4AutomataManager.h"

void __cdecl FUN_0090f574(cRZString *text, const char *format, ...);
extern cISC4City *DAT_00b43cec;

#pragma code_seg(".text$0050CCA0")
cISC4AutomataManager *cSC4AutomataManager::GetAutomataManagerForGroup(uint32_t group)
{
    cISC4AutomataManager *manager = DAT_00b43cec->GetVehicleManager();
    if (manager && manager->CanCreateGroup(group))
        return manager;
    manager = DAT_00b43cec->GetPedestrianManager();
    if (manager && manager->CanCreateGroup(group))
        return manager;
    manager = DAT_00b43cec->GetAircraftManager();
    if (manager && manager->CanCreateGroup(group))
        return manager;
    manager = DAT_00b43cec->GetWatercraftManager();
    if (manager && manager->CanCreateGroup(group))
        return manager;
    cRZString message;
    FUN_0090f574(&message, "Couldn't find automata manager for group 0x%4x!  (No automata exemplar instances exist for that automata group?)", group);
    return manager;
}
#pragma code_seg()
