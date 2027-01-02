#include "cISC4FireProtectionSimulator.h"
#include "cISC4Occupant.h"
#include "cISC4PoliceSimulator.h"
#include "cISC4PowerSimulator.h"
#include "cISCPropertyHolder.h"
#include "cSC4ResidentialSimulator.h"
#include "cSC4SubBudgetWindow.h"

extern cISC4PoliceSimulator *DAT_00b43d98_0077BC90;
extern cISC4PowerSimulator *DAT_00b43da0_0077BC90;
extern cISC4FireProtectionSimulator *DAT_00b43d78_0077BC90;
extern cISC4ResidentialSimulator *DAT_00b43da4_0077BC90;

#pragma code_seg(".text$0077BC90")
// Sets the funding of a building in the simulator that belongs to the purpose of its budget item.
bool cSC4SubBudgetWindow::SetOccupantFundingLevel(cISCPropertyHolder *occupant, bool equipment, float percent)
{
	cRZAutoRefCount<cISC4Occupant> building;
	if (!occupant->QueryInterface(0x26BB767E, building.AsPPVoid()))
		return false;

	switch (mPurpose)
	{
	case 0xCA565486:
		if (!building)
			return false;
		{
			cISC4ResidentialSimulator::tQueryData data;
			if (DAT_00b43da4_0077BC90->GetHospitalQueryData(building, &data))
			{
				if (equipment)
					data.equipmentFunding = percent * 0.01f;
				else
					data.staffFunding = percent * 0.01f;
				DAT_00b43da4_0077BC90->SetOccupantFundingPercentages(building, data.staffFunding, data.equipmentFunding, false);
				return true;
			}
		}
		break;
	case 0x0A567BAA:
		if (!building)
			return false;
		if (equipment)
			return false;
		DAT_00b43d98_0077BC90->SetStationFunding(building, percent * 0.01f);
		return true;
	case 0xEA567BC3:
		if (!building)
			return false;
		if (equipment)
			return false;
		DAT_00b43d78_0077BC90->SetStationFunding(building, percent * 0.01f);
		return true;
	case 0xCA58E540:
		if (!building)
			return false;
		if (equipment)
			return false;
		DAT_00b43da0_0077BC90->SetPowerPlantFundingPercentage(building, percent * 0.01f);
		return true;
	case 0xEA5654B6:
		if (!building)
			return false;
		{
			cISC4ResidentialSimulator::tQueryData data;
			if (DAT_00b43da4_0077BC90->GetSchoolQueryData(building, &data))
			{
				if (equipment)
					data.equipmentFunding = percent * 0.01f;
				else
					data.staffFunding = percent * 0.01f;
				DAT_00b43da4_0077BC90->SetOccupantFundingPercentages(building, data.staffFunding, data.equipmentFunding, true);
				return true;
			}
		}
		break;
	}
	return false;
}
#pragma code_seg()
