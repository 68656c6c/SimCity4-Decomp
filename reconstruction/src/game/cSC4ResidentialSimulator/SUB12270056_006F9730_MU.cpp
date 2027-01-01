#include "cSC4ResidentialSimulator.h"

extern SC4Percentage g_b4af90_006F9730;
extern SC4Percentage g_b0d440_006F9730;
#pragma code_seg(".text$006F9730")
SC4Percentage cSC4ResidentialSimulator::ChanceOfHealthStrike()
{
    SC4Percentage chance = g_b4af90_006F9730;
    if (HealthIsOnStrike())
        chance = g_b0d440_006F9730;
    else
    {
        for (unsigned i = 0; i < hospitals.size(); ++i)
        {
            SC4Percentage buildingsChance = GetChanceOfStrike(health, hospitals[i], 0x092453cb, 0x1a02);
            chance = SC4Percentage(chance + buildingsChance) - chance * buildingsChance;
        }
    }
    return chance;
}
#pragma code_seg()
