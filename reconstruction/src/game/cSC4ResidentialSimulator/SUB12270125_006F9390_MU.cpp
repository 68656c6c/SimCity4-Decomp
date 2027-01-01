#include "cISC4Occupant.h"
#include "cSCPropertyHelp.h"
#include "cSC4ResidentialSimulator.h"
extern SC4Percentage g_b4af90_006F9390;
extern SC4Percentage g_b0d440_006F9390;
#pragma code_seg(".text$006F9390")
SC4Percentage cSC4ResidentialSimulator::GetChanceOfStrike(tDepartmentData &data, const tOccupantList &buildings, uint32_t gradeProperty, uint32_t occupantGroup)
{
    SC4Percentage chance = g_b4af90_006F9390;
    if (data.isOnStrike)
        chance = g_b0d440_006F9390;
    else
    {
        SC4Percentage buildingChance = g_b4af90_006F9390;
        SC4Percentage grade = g_b4af90_006F9390;
        for (tOccupantList::const_iterator it = buildings.begin(), end = buildings.end(); it != end; ++it)
        {
            cISC4Occupant *building = *it;
            if (building->IsOccupantGroup(occupantGroup))
            {
                float value;
                if (cSCPropertyHelp::GetPropertyValue(building->AsPropertyHolder(), gradeProperty, value))
                    grade = value;
                buildingChance = data.strikeChance.GetOutputValue(grade.value * 100.0f) * 0.01f;
            }
            chance = buildingChance + chance - buildingChance * chance;
        }
    }
    return chance;
}
#pragma code_seg()
