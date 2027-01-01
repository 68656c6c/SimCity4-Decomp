// cSC4ResidentialSimulator::DoBuildingChanged (Mac name): keeps the budget line items and the lists of
// hospitals, schools and other service buildings up to date when a building is added or removed.
#include <algorithm>
#include "cISC4Occupant.h"
#include "cISC4BudgetSimulator.h"
#include "cISCPropertyHolder.h"
#include "cISC4LineItem.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4BuildingOccupant.h"
#include "cSCPropertyHelp.h"
#include "cSC4ResidentialSimulator.h"

struct tBuildingPurpose_006FB120
{
	int purpose;   // 1: residential
};

#pragma code_seg(".text$006FB120")
void cSC4ResidentialSimulator::DoBuildingChanged(cISC4BuildingOccupant *building, bool added)
{
	cISCPropertyHolder *holder = building->AsOccupant()->AsPropertyHolder();

	bool isHospital;
	cISC4BudgetSimulator::BudgetItem hospitalBudget;
	if (budgetSimulator->GetBudgetItemForPurpose(holder, 0xCA565486, hospitalBudget))
	{
		if (hospitalBudget.lineItem == 0)
		{
			hospitalBudget.lineItem = building->GetBuildingType();
			budgetSimulator->ChangeBudgetItemLine(holder, hospitalBudget.index, hospitalBudget.lineItem);
		}
		cISC4DepartmentBudget *department = budgetSimulator->GetDepartmentBudget(hospitalBudget.department);
		if (!department)
			return;
		if (added && !department->GetLineItem(hospitalBudget.lineItem))
			department->CreateLineItemForBuildingType(hospitalBudget.lineItem, true)->SetDisplayFlag(2, true);
		if (!added)
			department->RemoveLocallyFundedObject(holder, 0xCA565486);
		else
			department->AddLocallyFundedObject(holder, 0xCA565486);
		cISC4LineItem *lineItem = department->GetLineItem(hospitalBudget.lineItem);
		lineItem->SetSecondaryInfoField(lineItem->GetSecondaryInfoField() + (added ? 1 : -1));
		if (!added && lineItem->GetSecondaryInfoField() == 0)
			department->RemoveLineItem(hospitalBudget.lineItem);

		cISC4BudgetSimulator::BudgetItem equipmentBudget;
		if (budgetSimulator->GetBudgetItemForPurpose(holder, 0xEA56549E, equipmentBudget))
		{
			cISC4DepartmentBudget *equipmentDepartment = budgetSimulator->GetDepartmentBudget(equipmentBudget.department);
			if (!equipmentDepartment)
				return;
			if (!added)
				equipmentDepartment->RemoveLocallyFundedObject(holder, 0xEA56549E);
			else
				equipmentDepartment->AddLocallyFundedObject(holder, 0xEA56549E);
		}
		isHospital = true;
	}
	else
		isHospital = building->AsOccupant()->IsOccupantGroup(0x1507) || building->AsOccupant()->IsOccupantGroup(0x151C);
	if (isHospital)
	{
		if (added)
		{
			holder->AddProperty(0xC922015C, 0, 1, false);
			cSCPropertyHelp::SetPropertyValue(holder, 0xC922015C, static_cast<uint32_t>(-1));
			holder->AddProperty(0x092453CB, 0, 1, false);
			cSCPropertyHelp::SetPropertyValue(holder, 0x092453CB, 1.0f);
			holder->AddProperty(0xAA976BE7, 0, 1, false);
			cSCPropertyHelp::SetPropertyValue(holder, 0xAA976BE7, 1.0f);
			uint32_t capacity;
			cSCPropertyHelp::GetPropertyValue(holder, 0x69220415, capacity);
			holder->AddProperty(0x49244B21, 0, 1, false);
			cSCPropertyHelp::SetPropertyValue(holder, 0x49244B21, capacity);
			building->AddRef();
			newHospitals.push_back(building->AsOccupant());
			buildingsChanged = true;
		}
		else
		{
			bool removed = false;
			for (uint32_t i = 0; i < hospitals.size(); ++i)
			{
				tOccupantList::iterator it = std::find(hospitals[i].begin(), hospitals[i].end(), building->AsOccupant());
				if (it != hospitals[i].end())
				{
					hospitals[i].erase(it);
					building->AsOccupant()->Release();
					buildingsChanged = true;
					removed = true;
					break;
				}
			}
			if (!removed)
			{
				tOccupantList::iterator it = std::find(newHospitals.begin(), newHospitals.end(), building->AsOccupant());
				if (it != newHospitals.end())
				{
					newHospitals.erase(it);
					building->AsOccupant()->Release();
					buildingsChanged = true;
				}
			}
		}
	}

	bool isSchool;
	cISC4BudgetSimulator::BudgetItem schoolBudget;
	if (budgetSimulator->GetBudgetItemForPurpose(holder, 0xEA5654B6, schoolBudget))
	{
		if (schoolBudget.lineItem == 0)
		{
			schoolBudget.lineItem = building->GetBuildingType();
			budgetSimulator->ChangeBudgetItemLine(holder, schoolBudget.index, schoolBudget.lineItem);
		}
		cISC4DepartmentBudget *department = budgetSimulator->GetDepartmentBudget(schoolBudget.department);
		if (!department)
			return;
		if (added && !department->GetLineItem(schoolBudget.lineItem))
			department->CreateLineItemForBuildingType(schoolBudget.lineItem, true)->SetDisplayFlag(2, true);
		if (!added)
			department->RemoveLocallyFundedObject(holder, 0xEA5654B6);
		else
			department->AddLocallyFundedObject(holder, 0xEA5654B6);
		cISC4LineItem *lineItem = department->GetLineItem(schoolBudget.lineItem);
		lineItem->SetSecondaryInfoField(lineItem->GetSecondaryInfoField() + (added ? 1 : -1));
		if (!added && lineItem->GetSecondaryInfoField() == 0)
			department->RemoveLineItem(schoolBudget.lineItem);

		cISC4BudgetSimulator::BudgetItem equipmentBudget;
		if (budgetSimulator->GetBudgetItemForPurpose(holder, 0x4A5654BA, equipmentBudget))
		{
			cISC4DepartmentBudget *equipmentDepartment = budgetSimulator->GetDepartmentBudget(equipmentBudget.department);
			if (!equipmentDepartment)
				return;
			if (!added)
				equipmentDepartment->RemoveLocallyFundedObject(holder, 0x4A5654BA);
			else
				equipmentDepartment->AddLocallyFundedObject(holder, 0x4A5654BA);
		}
		isSchool = true;
	}
	else
		isSchool = building->AsOccupant()->IsOccupantGroup(0x1503) || building->AsOccupant()->IsOccupantGroup(0x151B);
	if (isSchool)
	{
		if (added)
		{
			holder->AddProperty(0x09220161, 0, 1, false);
			cSCPropertyHelp::SetPropertyValue(holder, 0x09220161, static_cast<uint32_t>(-1));
			holder->AddProperty(0x292453C5, 0, 1, false);
			cSCPropertyHelp::SetPropertyValue(holder, 0x292453C5, 1.0f);
			holder->AddProperty(0x2A976C20, 0, 1, false);
			cSCPropertyHelp::SetPropertyValue(holder, 0x2A976C20, 1.0f);
			uint32_t capacity;
			cSCPropertyHelp::GetPropertyValue(holder, 0x8922041B, capacity);
			holder->AddProperty(0xE9244B2E, 0, 1, false);
			cSCPropertyHelp::SetPropertyValue(holder, 0xE9244B2E, capacity);
			building->AddRef();
			newSchools.push_back(building->AsOccupant());
			buildingsChanged = true;
		}
		else
		{
			bool removed = false;
			for (uint32_t i = 0; i < schools.size(); ++i)
			{
				tOccupantList::iterator it = std::find(schools[i].begin(), schools[i].end(), building->AsOccupant());
				if (it != schools[i].end())
				{
					schools[i].erase(it);
					building->AsOccupant()->Release();
					buildingsChanged = true;
					removed = true;
					break;
				}
			}
			if (!removed)
			{
				tOccupantList::iterator it = std::find(newSchools.begin(), newSchools.end(), building->AsOccupant());
				if (it != newSchools.end())
				{
					newSchools.erase(it);
					building->AsOccupant()->Release();
					buildingsChanged = true;
				}
			}
			// (the binary runs this loop and does not use its result)
			bool noSchools = newSchools.empty();
			for (uint32_t i = 0; i < schools.size() && noSchools; ++i)
				noSchools = schools[i].empty();
		}
	}

	float radius, strength;
	if (cSCPropertyHelp::GetPropertyValue(holder, 0x6A19F6B5, radius) && cSCPropertyHelp::GetPropertyValue(holder, 0xAA19F6EA, strength) && radius > 0.0f && strength > 0.0f)
	{
		if (added)
		{
			building->AsOccupant()->AddRef();
			newOtherBuildings.push_back(building->AsOccupant());
		}
		else
		{
			tOccupantList::iterator it = std::find(otherBuildings.begin(), otherBuildings.end(), building->AsOccupant());
			if (it != otherBuildings.end())
			{
				otherBuildings.erase(it);
				building->AsOccupant()->Release();
			}
			else
			{
				it = std::find(newOtherBuildings.begin(), newOtherBuildings.end(), building->AsOccupant());
				if (it != newOtherBuildings.end())
				{
					newOtherBuildings.erase(it);
					building->AsOccupant()->Release();
				}
			}
		}
		buildingsChanged = true;
	}
	if (reinterpret_cast<const tBuildingPurpose_006FB120 &>(building->GetBuildingProfile()).purpose == 1)
		buildingsChanged = true;
}
#pragma code_seg()
