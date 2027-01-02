#include "cISC4AutomataScriptSystem.h"
#include "cSC4AutomataManager.h"

class cSC4OccupantGroupTemplate
{
public:
	uint32_t GetSourceGroup();   // 0x00505330, of this group or of the first one above that has one; name is ours

	char pad_0x00[0xc];
	cSC4OccupantGroupTemplate *parent;   // +0x0c
	char pad_0x10[0x5c];
	uint32_t sourceGroup;                // +0x6c, group of the buildings where the automata come from
};

#pragma code_seg(".text$00505410")
uint32_t cSC4AutomataManager::GetSourceBuildingCountForAutomataGroup(uint32_t id) const
{
    uint32_t count = 0;
    if (scriptSystem)
    {
        cSC4OccupantGroupTemplate *group = reinterpret_cast<cSC4OccupantGroupTemplate *>(scriptSystem->GetAutomataGroup(id));
        if (group)
        {
            uint32_t sourceGroup;
            if (group->sourceGroup)
                sourceGroup = group->sourceGroup;
            else if (group->parent)
                sourceGroup = group->parent->GetSourceGroup();
            else
                sourceGroup = 0;
            count = GetSourceBuildingCount(sourceGroup);
        }
    }
    return count;
}
#pragma code_seg()
