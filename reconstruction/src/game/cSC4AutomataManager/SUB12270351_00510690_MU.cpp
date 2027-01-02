#include "cRZVariant.h"
#include "cIGZCOM.h"
#include "cISC4City.h"
#include "cISC4CitySituationManager.h"
#include "cISC4AutomataScriptSystem.h"
#include "cSC4Automaton.h"
#include "cSC4AutomataManager.h"

class cSC4OccupantGroupTemplate
{
public:
    uint32_t GetAutomatonClassID();             // 0x0051C3B0
    const cRZVariant *GetGroupIDVariant();      // 0x0051CD90
};

cIGZCOM *RZGetFramework();                      // 0x0090DDF1

extern cISC4City *gCity_00510690;                        // 0x00B43CEC
extern float gFadeInSeconds_00510690;                    // 0x00B21C84

#pragma code_seg(".text$00510690")
cISC4Automaton *cSC4AutomataManager::CreateAutomatonInternal(uint32_t group, uint32_t flags, const cGZPersistResourceKey &modelKey, const tExemplarData *exemplar, uint8_t requestedPriority)
{
    cSC4Automaton *newAutomaton = 0;
    uint8_t priority = requestedPriority;
    if (priority < 0xff && gCity_00510690)
    {
        cISC4CitySituationManager *manager = gCity_00510690->GetCitySituationManager();
        if (manager && manager->IsSituationAvailable(group) && manager->GetTrackedAutomataCount() < manager->GetMaxCSI())
            priority = 0xfe;
    }
    if (priority == 0 && !isActive)
        return 0;
    if (automataCount > maxAutomata && !AdjustCountForAutomaton(priority) && !(flags & 0x80) && priority < 0xff)
        return 0;

    if (!exemplar)
    {
        if (modelKey.instance)
            exemplar = FindExemplarFromModelKey(modelKey);
        else
            exemplar = ChooseRandomExemplar(group, 0, -1, -1);
    }

    cSC4OccupantGroupTemplate *groupTemplate;
    if (exemplar)
        groupTemplate = reinterpret_cast<cSC4OccupantGroupTemplate *>(scriptSystem->GetAutomataGroup(exemplar->automataGroup));
    else
        groupTemplate = reinterpret_cast<cSC4OccupantGroupTemplate *>(scriptSystem->GetAutomataGroup(group));
    if (!groupTemplate)
        groupTemplate = reinterpret_cast<cSC4OccupantGroupTemplate *>(scriptSystem->GetAutomataGroup(defaultGroup));
    uint32_t classID = groupTemplate ? groupTemplate->GetAutomatonClassID() : 0;
    if (!classID)
        classID = defaultClassID;

    RZGetFramework()->GetClassObject(classID, 0xa9b40f05, reinterpret_cast<void **>(&newAutomaton));
    if (newAutomaton)
    {
        cSC4Automaton *automaton = newAutomaton;
        automaton->SetPriority(priority);
        automaton->SetAutomataFlag(flags, true);
        if (modelKey.instance)
            automaton->AddModelResourceKey(modelKey);
        else if (exemplar)
            automaton->AddModelResourceKey(exemplar->modelKey);
        if (exemplar)
        {
            cISCPropertyHolder *properties = automaton->AsPropertyHolder();
            automaton->SetResExemplar(exemplar->exemplar);
            cRZVariant groups;
            groups.RefUint32(const_cast<uint32_t *>(exemplar->groups), exemplar->groupCount);
            properties->AddProperty(0xaa1dd396, &groups, false);
            if (exemplar->alwaysVisible)
                automaton->SetAutomataFlag(0x100000, true);
        }
        else if (groupTemplate)
        {
            const cRZVariant *groups = groupTemplate->GetGroupIDVariant();
            automaton->AsPropertyHolder()->AddProperty(0xaa1dd396, groups, false);
        }
        automaton->SetAutomataGroup(groupTemplate);
        automaton->SetOpacity(0.0f, 0.0f);
        automaton->SetOpacity(1.0f, gFadeInSeconds_00510690);
    }
    return newAutomaton;
}
#pragma code_seg()
