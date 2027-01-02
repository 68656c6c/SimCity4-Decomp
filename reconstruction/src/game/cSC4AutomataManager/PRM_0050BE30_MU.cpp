#include "cISC4LandfillDeveloper.h"
#include "cSC4AutomataManager.h"

extern cISC4LandfillDeveloper *DAT_00b43d28_0050BE30;

#pragma code_seg(".text$0050BE30")
uint32_t cSC4AutomataManager::GetSourceBuildingCount(uint32_t group) const
{
    uint32_t count = 0;
    if (group == 0x1402 || group == 0x1406)
    {
        if (DAT_00b43d28_0050BE30)
            count = DAT_00b43d28_0050BE30->GetLandfillTileCount();
    }
    else
    {
        std::hash_map<uint32_t, int32_t>::const_iterator it = sourceBuildingCounts.find(group);
        if (it != sourceBuildingCounts.end())
            count = (*it).second;
    }
    return count;
}
#pragma code_seg()
