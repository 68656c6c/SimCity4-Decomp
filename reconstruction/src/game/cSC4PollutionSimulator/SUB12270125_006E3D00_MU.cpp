#include "cISC4City.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"
#include "cS3DVector3.h"
#include "cSC4PollutionSimulator.h"
#include "cSCPropertyHelp.h"

extern cISC4City *gCity_00B43CEC;
extern cISC4LotManager *gLotManager_00B43D08;
extern SC4Percentage gNoPercentage_00B49BC4;   // 0%, kSC4PercentageZero in the Mac build

#pragma code_seg(".text$006E3D00")
// Raises the age of the occupants of a list by the funding and the load, and marks the lots of the old ones.
void cSC4PollutionSimulator::AgeOccupantList(tOccupantList &occupants, uint32_t usedProperty, uint32_t capacityProperty)
{
	tOccupantList::iterator end = occupants.end();
	for (tOccupantList::iterator it = occupants.begin(); it != end; ++it)
	{
		cISC4Occupant *occupant = *it;
		cISCPropertyHolder *holder = occupant->AsPropertyHolder();
		uint32_t capacity = 0;
		int32_t used = 0;
		SC4Percentage load = gNoPercentage_00B49BC4;
		float age = 0.0f;
		float rate = 0.0f;
		float neglectedAge = 99.0f;
		float worstAge = 99.0f;
		SC4Percentage *funding = departmentBudget->GetFundingPercentage();
		if (usedProperty != 0)
		{
			cSCPropertyHelp::GetPropertyValue(holder, usedProperty, used);
			GetCurrentCapacity(capacityProperty, occupant, capacity);
			if (capacity > 0 && used > 0)
				load = (float)used / (float)capacity;
		}
		else if (recyclingCenterCount > 0)
		{
			load = (float)garbageRecycled / (float)recyclingCenterCount;
		}
		cSCPropertyHelp::GetPropertyValue(holder, 0xc910b4cf, age);
		cSCPropertyHelp::GetPropertyValue(holder, 0xea1cf220, rate);
		cSCPropertyHelp::GetPropertyValue(holder, 0xea1cf221, neglectedAge);
		cSCPropertyHelp::GetPropertyValue(holder, 0xea1cf222, worstAge);
		float fundingShare = funding->value;
		load = agingByLoad.GetOutputValue(load);
		age += agingByFunding.GetOutputValue(fundingShare) * rate * load;
		cSCPropertyHelp::SetPropertyValue(holder, 0xc910b4cf, age);
		if (age >= worstAge || age >= neglectedAge)
		{
			cS3DVector3 position;
			occupant->GetPosition(&position);
			int cellX, cellZ;
			gCity_00B43CEC->PositionToCell(position.x, position.z, cellX, cellZ);
			cISC4Lot *lot = gLotManager_00B43D08->GetLot(cellX, cellZ, 0);
			if (lot)
			{
				if (age >= worstAge)
					lot->SetCondition(4);
				else if (age >= neglectedAge)
					lot->SetCondition(2);
			}
		}
	}
}
#pragma code_seg()
