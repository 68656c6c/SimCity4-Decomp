#include <algorithm>
#include <vector>
#include "cISC4BudgetSimulator.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4Occupant.h"
#include "cSC4ProtectionSimulator.h"

// The body of 0x006F6110, which cl has expanded in the function below.
inline void cSC4ProtectionSimulator::UpdateBothGridsByPosition(float x, float z, float radius)
{
	int32_t tractX, tractZ;
	protectionGrid->PositionToTract(x, z, tractX, tractZ);
	int32_t tractRadius = (int32_t)(protectionGrid->GetOneOverTractWidthX() * radius);
	UpdateUnadjustedProtectionGrid();
	CalculateAndWriteAdjustedGridDataByCell(tractX, tractZ, tractRadius, unadjustedGrid->GetGridData(), protectionGrid->GetGridData());
}

#pragma code_seg(".text$006F6610")
void cSC4ProtectionSimulator::DoOccupantInserted(cISC4Occupant *station)
{
	ProtectionEffect effect;
	if (station->GetType() == 0x278128a0 && ProtectionGetStationEffect(station, &effect))
	{
		station->AddRef();
		stations.push_back(station);
		uint32_t count;
		GetDispatchesAtStation(station, 0, 0, &count);
		ProtectionSetStationAvailabilityFlags(station, (1 << count) - 1);
		std::vector<bool> isUsed;
		isUsed.resize(nextCallNumber);
		for (SC4OccupantList::iterator it = stations.begin(); it != stations.end(); ++it)
		{
			if (*it != station)
			{
				uint32_t firstUsed, usedCount;
				GetDispatchesAtStation(*it, 0, &firstUsed, &usedCount);
				for (uint32_t i = 0; i < usedCount; i++)
					isUsed[firstUsed + i] = true;
			}
		}
		// The first gap in the call numbers that is big enough
		uint32_t first = 1;
		while (first < nextCallNumber)
		{
			uint32_t i;
			for (i = 0; i < count; i++)
			{
				if (isUsed[first + i])
					break;
			}
			if (i >= count)
				break;
			first += i + 1;
		}
		ProtectionSetStationBaseCallNumber(station, first);
		nextCallNumber = std::max(nextCallNumber, first + count);
		cISC4BudgetSimulator::BudgetItem item;
		if (budgetSimulator->GetBudgetItemForPurpose(station->AsPropertyHolder(), budgetPurpose, item))
		{
			cISC4DepartmentBudget *department = budgetSimulator->GetDepartmentBudget(item.department);
			if (department)
				department->AddLocallyFundedObject(station->AsPropertyHolder(), budgetPurpose);
		}
		UpdateBothGridsByPosition(effect.x, effect.z, effect.radius);
	}
}
#pragma code_seg()
