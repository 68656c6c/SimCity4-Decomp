#include "cIGZDate.h"
#include "cISC4AutomataControllerManager.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISC4Simulator.h"
#include "cRZString.h"
#include "cSC4PoliceSimulator.h"
#include "cSCPropertyHelp.h"

extern SC4Percentage gFullPercentage_00B0D3FC;
extern const char *gStrikeControllerGroup_00B0D3F8;
extern cISC4City *gCity_00B43CEC;

#pragma code_seg(".text$006E1830")
bool cSC4PoliceSimulator::UpdateStrikingState(cISC4Occupant *station)
{
	uint32_t today = city->GetSimulator()->GetSimDate()->DayNumber();
	uint32_t oldStart = 0;
	cSCPropertyHelp::GetPropertyValue(station->AsPropertyHolder(), 0xeaa69f83, oldStart);
	uint32_t start = oldStart;
	if (start != 0)
	{
		if (today - start > maxStrikeDays)
			start = 0;
		else
		{
			SC4Percentage funding = gFullPercentage_00B0D3FC;
			cISC4BudgetSimulator::BudgetItem item;
			if (budgetSimulator->GetBudgetItemForPurpose(station->AsPropertyHolder(), budgetPurpose, item))
				funding = item.funding;
			if (funding.value >= strikeEndFunding.value)
				start = 0;
		}
	}
	else
	{
		SC4Percentage funding = gFullPercentage_00B0D3FC;
		cISC4BudgetSimulator::BudgetItem item;
		if (budgetSimulator->GetBudgetItemForPurpose(station->AsPropertyHolder(), budgetPurpose, item))
			funding = item.funding;
		float chance = strikeChanceCurve.GetOutputValue(funding.value * 100.0f);
		if (random.RandomDoubleUniform() < chance * 0.01f)
			start = today;
	}
	if (start != oldStart)
	{
		cSCPropertyHelp::SetPropertyValue(station->AsPropertyHolder(), 0xeaa69f83, start);
		cISC4AutomataControllerManager *controllerManager = gCity_00B43CEC->GetAutomataControllerManager();
		if (controllerManager)
		{
			if (start != 0)
				controllerManager->AddControllersFromOccupantGroup(gStrikeControllerGroup_00B0D3F8, station, 0);
			else
				controllerManager->RemoveControllersFromOccupantGroup(gStrikeControllerGroup_00B0D3F8, station);
		}
		return true;
	}
	return false;
}
#pragma code_seg()
