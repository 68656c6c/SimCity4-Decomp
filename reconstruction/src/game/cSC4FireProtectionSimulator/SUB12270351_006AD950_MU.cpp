// Chance that the fire budgetSimulator strike: 1 - product of (1 - chance) over all budgetSimulator (names inferred).
#include <list>
#include "cISC4BudgetSimulator.h"
#include "cISC4Occupant.h"
#include "SC4Percentage.h"
#include "cSC4ResponseCurve.h"
struct BudgetItem { unsigned long id; int field_0x04[3]; long funding; int field_0x14[2]; SC4Percentage strength; };
extern SC4Percentage gNone_006AD950;      // 0xB49034
extern SC4Percentage gFull_006AD950;      // 0xB0D28C
class cSC4FireProtectionSimulator_006AD950
{
public:
    char pad_0x00[0x74];
    cISC4BudgetSimulator *budgetSimulator;
    char pad_0x78[0x88 - 0x78];
    std::list<cISC4Occupant *> occupants;
    char pad_0x8c[0xa4 - 0x8c];
    bool strike;
    char pad_0xa5[0xb0 - 0xa5];
    unsigned long type;
    char pad_0xb4[0xf0 - 0xb4];
    cSC4ResponseCurve curve;
    SC4Percentage GetChanceOfStrike();
};
#pragma code_seg(".text$006AD950")
SC4Percentage cSC4FireProtectionSimulator_006AD950::GetChanceOfStrike()
{
    SC4Percentage chance = gNone_006AD950;
    if (strike)
        chance = gFull_006AD950;
    else
    {
        for (std::list<cISC4Occupant *>::iterator it = occupants.begin(), end = occupants.end(); it != end; ++it)
        {
            SC4Percentage strength = gFull_006AD950;
            BudgetItem info;
            if (budgetSimulator->GetBudgetItemForPurpose((*it)->AsPropertyHolder(), type, reinterpret_cast<cISC4BudgetSimulator::BudgetItem &>(info)))
                strength = info.strength;
            float response = curve.GetOutputValue(strength.value * 100.0f);
            strength.value = response * 0.01f;
            chance.value = chance.value + strength.value - chance.value * strength.value;
        }
    }
    return chance;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
