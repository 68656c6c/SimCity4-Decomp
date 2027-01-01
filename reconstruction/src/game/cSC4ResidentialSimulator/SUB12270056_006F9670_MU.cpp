#include "cSC4ResidentialSimulator.h"

extern SC4Percentage g_b4af90_006F9670;
extern SC4Percentage g_b0d440_006F9670;
#pragma code_seg(".text$006F9670")
SC4Percentage cSC4ResidentialSimulator::ChanceOfSchoolStrike()
{
    SC4Percentage chance = g_b4af90_006F9670;
    if (SchoolIsOnStrike())
        chance = g_b0d440_006F9670;
    else
    {
        for (uint32_t i = 0; i < schools.size(); ++i)
        {
            SC4Percentage buildingsChance = GetChanceOfStrike(education, schools[i], 0x292453c5, 0x1a03);
            chance = SC4Percentage(chance + buildingsChance) - chance * buildingsChance;
        }
    }
    return chance;
}
#pragma code_seg()
