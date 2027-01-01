#include "cISC4BudgetSimulator.h"
#include "cISC4Occupant.h"
#include "cSC4ResidentialSimulator.h"

extern SC4Percentage g_b0d440_006F8710;
#pragma code_seg(".text$006F8710")
void cSC4ResidentialSimulator::GetOccupantEfficiencyRatings(cISC4Occupant *occupant, SC4Percentage &staffEfficiency, SC4Percentage &equipmentEfficiency, bool isSchool, bool ignoreStrike)
{
    staffEfficiency = g_b0d440_006F8710;
    equipmentEfficiency = g_b0d440_006F8710;
    SC4Percentage staffFunding;
    SC4Percentage equipmentFunding;
    cISC4BudgetSimulator::BudgetItem item;
    GetOccupantFundingPercentages(occupant, staffFunding, equipmentFunding, isSchool);
    if (isSchool)
    {
        if (!budgetSimulator->GetBudgetItemForPurpose(occupant->AsPropertyHolder(), 0xea5654b6, item))
        {
            return;
        }
        if (!ignoreStrike && IsBuildingOnStrike(occupant))
        {
            staffEfficiency = staffFunding * education.strikeEfficiency;
        }
        else
        {
            staffEfficiency = education.staffEfficiency.GetOutputValue(staffFunding * 100.0f) * 0.01f;
        }
        float percent = education.equipmentEfficiency.GetOutputValue(equipmentFunding * 100.0f);
        equipmentEfficiency = percent * 0.01f;
        return;
    }
    if (budgetSimulator->GetBudgetItemForPurpose(occupant->AsPropertyHolder(), 0xca565486, item))
    {
        if (!ignoreStrike && IsBuildingOnStrike(occupant))
        {
            staffEfficiency = staffFunding * health.strikeEfficiency;
        }
        else
        {
            staffEfficiency = health.staffEfficiency.GetOutputValue(staffFunding * 100.0f) * 0.01f;
        }
        float percent = health.equipmentEfficiency.GetOutputValue(equipmentFunding * 100.0f);
        equipmentEfficiency = percent * 0.01f;
    }
}
