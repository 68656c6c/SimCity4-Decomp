// cSC4ResidentialSimulator_006FB120::DoBuildingChanged (Mac name): keeps the budget line items and the lists of
// hospitals, schools and other service buildings up to date when a building is added or removed.
#include <stddef.h>
#include <list>
#include <vector>
#include <algorithm>
#include "cISC4Occupant.h"
#include "cISC4BudgetSimulator.h"
#include "cISCPropertyHolder.h"
#include "cISC4LineItem.h"
#include "cISC4DepartmentBudget.h"
#include "cGZAllocatorServiceSTLAllocator.h"

struct cIGZAllocatorService_006FB120 {
	virtual void vfn_0x00_006FB120(); virtual void vfn_0x04_006FB120(); virtual void vfn_0x08_006FB120();
	virtual void *Allocate(uint32_t n);
	virtual void Deallocate(void *p);
};
extern cIGZAllocatorService_006FB120 *gListAllocService_006FB120;   // 0xB207E4


bool GetPropertyValue_006FB120(cISCPropertyHolder *holder, uint32_t id, float &value);      // 0x005FD4F0
bool GetPropertyValue_006FB120(cISCPropertyHolder *holder, uint32_t id, uint32_t &value);   // 0x005FD480
void SetPropertyValue_006FB120(cISCPropertyHolder *holder, uint32_t id, float value);       // 0x005FE4F0
void SetPropertyValue_006FB120(cISCPropertyHolder *holder, uint32_t id, uint32_t value);    // 0x005FE3C0

struct tBuildingPurpose_006FB120
{
	int purpose;   // 1: residential
};

class cISC4BuildingOccupant_006FB120
{
public:
	virtual void vfn_0x00();
	virtual uint32_t AddRef();                          // +0x04
	virtual uint32_t Release();                         // +0x08
	virtual cISC4Occupant *AsOccupant();                // +0x0c
	virtual uint32_t GetBuildingType();                 // +0x10
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
	virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual const tBuildingPurpose_006FB120 *GetBuildingProfile();       // +0x2c
};

struct BudgetItem
{
	uint32_t department;
	uint32_t lineItem;
	int field_0x08[4];
	uint32_t purpose;
	float fundingRatio_006FB120;                                 // +0x1c
	BudgetItem() : fundingRatio_006FB120(0.0f) {}
};

typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > tOccupantList_006FB120;

class cSC4ResidentialSimulator_006FB120
{
public:
	void DoBuildingChanged(cISC4BuildingOccupant_006FB120 *building, bool added);

	char pad_0x000[0xa0];
	bool mBuildingsChanged;                             // +0x0a0
	char pad_0x0a1[0xd0 - 0xa1];
	cISC4BudgetSimulator *mBudgetSimulator;             // +0x0d0
	char pad_0x0d4[0x19c - 0xd4];
	tOccupantList_006FB120 mNewSchools;                          // +0x19c
	tOccupantList_006FB120 mNewHospitals;                        // +0x1a0
	tOccupantList_006FB120 mNewOtherBuildings;                   // +0x1a4
	std::vector<tOccupantList_006FB120> mSchools;                // +0x1a8
	std::vector<tOccupantList_006FB120> mHospitals;              // +0x1b4
	tOccupantList_006FB120 mOtherBuildings;                      // +0x1c0
};

#pragma code_seg(".text$006FB120")
void cSC4ResidentialSimulator_006FB120::DoBuildingChanged(cISC4BuildingOccupant_006FB120 *building, bool added)
{
	cISCPropertyHolder *holder = building->AsOccupant()->AsPropertyHolder();

	bool isHospital;
	BudgetItem hospitalBudget;
	if (mBudgetSimulator->GetBudgetItemForPurpose(holder, 0xCA565486, reinterpret_cast<cISC4BudgetSimulator::BudgetItem &>(hospitalBudget)))
	{
		if (hospitalBudget.lineItem == 0)
		{
			hospitalBudget.lineItem = building->GetBuildingType();
			mBudgetSimulator->ChangeBudgetItemLine(holder, hospitalBudget.purpose, hospitalBudget.lineItem);
		}
		cISC4DepartmentBudget *department = mBudgetSimulator->GetDepartmentBudget(hospitalBudget.department);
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

		BudgetItem staffBudget;
		if (mBudgetSimulator->GetBudgetItemForPurpose(holder, 0xEA56549E, reinterpret_cast<cISC4BudgetSimulator::BudgetItem &>(staffBudget)))
		{
			cISC4DepartmentBudget *staffDepartment = mBudgetSimulator->GetDepartmentBudget(staffBudget.department);
			if (!staffDepartment)
				return;
			if (!added)
				staffDepartment->RemoveLocallyFundedObject(holder, 0xEA56549E);
			else
				staffDepartment->AddLocallyFundedObject(holder, 0xEA56549E);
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
			SetPropertyValue_006FB120(holder, 0xC922015C, static_cast<uint32_t>(-1));
			holder->AddProperty(0x092453CB, 0, 1, false);
			SetPropertyValue_006FB120(holder, 0x092453CB, 1.0f);
			holder->AddProperty(0xAA976BE7, 0, 1, false);
			SetPropertyValue_006FB120(holder, 0xAA976BE7, 1.0f);
			uint32_t capacity;
			GetPropertyValue_006FB120(holder, 0x69220415, capacity);
			holder->AddProperty(0x49244B21, 0, 1, false);
			SetPropertyValue_006FB120(holder, 0x49244B21, capacity);
			building->AddRef();
			mNewHospitals.push_back(building->AsOccupant());
			mBuildingsChanged = true;
		}
		else
		{
			bool removed = false;
			for (uint32_t i = 0; i < mHospitals.size(); ++i)
			{
				tOccupantList_006FB120::iterator it = std::find(mHospitals[i].begin(), mHospitals[i].end(), building->AsOccupant());
				if (it != mHospitals[i].end())
				{
					mHospitals[i].erase(it);
					building->AsOccupant()->Release();
					mBuildingsChanged = true;
					removed = true;
					break;
				}
			}
			if (!removed)
			{
				tOccupantList_006FB120::iterator it = std::find(mNewHospitals.begin(), mNewHospitals.end(), building->AsOccupant());
				if (it != mNewHospitals.end())
				{
					mNewHospitals.erase(it);
					building->AsOccupant()->Release();
					mBuildingsChanged = true;
				}
			}
		}
	}

	bool isSchool;
	BudgetItem schoolBudget;
	if (mBudgetSimulator->GetBudgetItemForPurpose(holder, 0xEA5654B6, reinterpret_cast<cISC4BudgetSimulator::BudgetItem &>(schoolBudget)))
	{
		if (schoolBudget.lineItem == 0)
		{
			schoolBudget.lineItem = building->GetBuildingType();
			mBudgetSimulator->ChangeBudgetItemLine(holder, schoolBudget.purpose, schoolBudget.lineItem);
		}
		cISC4DepartmentBudget *department = mBudgetSimulator->GetDepartmentBudget(schoolBudget.department);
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

		BudgetItem staffBudget;
		if (mBudgetSimulator->GetBudgetItemForPurpose(holder, 0x4A5654BA, reinterpret_cast<cISC4BudgetSimulator::BudgetItem &>(staffBudget)))
		{
			cISC4DepartmentBudget *staffDepartment = mBudgetSimulator->GetDepartmentBudget(staffBudget.department);
			if (!staffDepartment)
				return;
			if (!added)
				staffDepartment->RemoveLocallyFundedObject(holder, 0x4A5654BA);
			else
				staffDepartment->AddLocallyFundedObject(holder, 0x4A5654BA);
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
			SetPropertyValue_006FB120(holder, 0x09220161, static_cast<uint32_t>(-1));
			holder->AddProperty(0x292453C5, 0, 1, false);
			SetPropertyValue_006FB120(holder, 0x292453C5, 1.0f);
			holder->AddProperty(0x2A976C20, 0, 1, false);
			SetPropertyValue_006FB120(holder, 0x2A976C20, 1.0f);
			uint32_t capacity;
			GetPropertyValue_006FB120(holder, 0x8922041B, capacity);
			holder->AddProperty(0xE9244B2E, 0, 1, false);
			SetPropertyValue_006FB120(holder, 0xE9244B2E, capacity);
			building->AddRef();
			mNewSchools.push_back(building->AsOccupant());
			mBuildingsChanged = true;
		}
		else
		{
			bool removed = false;
			for (uint32_t i = 0; i < mSchools.size(); ++i)
			{
				tOccupantList_006FB120::iterator it = std::find(mSchools[i].begin(), mSchools[i].end(), building->AsOccupant());
				if (it != mSchools[i].end())
				{
					mSchools[i].erase(it);
					building->AsOccupant()->Release();
					mBuildingsChanged = true;
					removed = true;
					break;
				}
			}
			if (!removed)
			{
				tOccupantList_006FB120::iterator it = std::find(mNewSchools.begin(), mNewSchools.end(), building->AsOccupant());
				if (it != mNewSchools.end())
				{
					mNewSchools.erase(it);
					building->AsOccupant()->Release();
					mBuildingsChanged = true;
				}
			}
			// (the binary runs this loop and does not use its result)
			bool noSchools = mNewSchools.empty();
			for (uint32_t i = 0; i < mSchools.size() && noSchools; ++i)
				noSchools = mSchools[i].empty();
		}
	}

	float radius, strength;
	if (GetPropertyValue_006FB120(holder, 0x6A19F6B5, radius) && GetPropertyValue_006FB120(holder, 0xAA19F6EA, strength) && radius > 0.0f && strength > 0.0f)
	{
		if (added)
		{
			building->AsOccupant()->AddRef();
			mNewOtherBuildings.push_back(building->AsOccupant());
		}
		else
		{
			tOccupantList_006FB120::iterator it = std::find(mOtherBuildings.begin(), mOtherBuildings.end(), building->AsOccupant());
			if (it != mOtherBuildings.end())
			{
				mOtherBuildings.erase(it);
				building->AsOccupant()->Release();
			}
			else
			{
				it = std::find(mNewOtherBuildings.begin(), mNewOtherBuildings.end(), building->AsOccupant());
				if (it != mNewOtherBuildings.end())
				{
					mNewOtherBuildings.erase(it);
					building->AsOccupant()->Release();
				}
			}
		}
		mBuildingsChanged = true;
	}
	if (building->GetBuildingProfile()->purpose == 1)
		mBuildingsChanged = true;
}
#pragma code_seg()
