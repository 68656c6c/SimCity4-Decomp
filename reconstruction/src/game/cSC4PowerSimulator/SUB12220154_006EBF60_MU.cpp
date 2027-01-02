#include <list>
#include <string.h>
#include <vector>
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4LineItem.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cISC4PowerLineOccupant.h"
#include "cISC4PowerPoleOccupant.h"
#include "cS3DVector3.h"
#include "cSC4PowerSimulator.h"
#include "cSCPropertyHelp.h"
#include "gzcom.h"
#include "SC4Rect.h"

struct sBoundingBox_006EBF60
{
	cS3DVector3 minCorner;
	cS3DVector3 maxCorner;
	sBoundingBox_006EBF60() : minCorner(1.0f, 1.0f, 1.0f), maxCorner(0.0f, 0.0f, 0.0f) {}
};
extern cISC4BudgetSimulator *gBudgetSimulator_00B43D64;

#pragma code_seg(".text$006EBF60")
void cSC4PowerSimulator::DoOccupantRemoved(cISC4Occupant *occupant)
{
	if (!isActive)
		return;
	SC4Rect<int32_t> cells;
	uint32_t type = occupant->GetType();
	if (type == 0x2890d4de)
	{
		cISC4PowerPoleOccupant *pole;
		if (occupant->QueryInterface(0xa8c86142, (void **)&pole))
		{
			if (!pole->IsPreview())
			{
				int x, z;
				pole->GetCell(x, z);
				cells.left = x;
				cells.right = x;
				cells.top = z;
				cells.bottom = z;
				ExpandRectToIncludeNeighborhood(cells);
				AddChangedCells(cells);
				for (std::vector<cISC4PowerPoleOccupant *>::iterator it = powerPoles.begin(), last = powerPoles.end(); it != last; ++it)
				{
					cISC4PowerPoleOccupant *candidate = *it;
					if (candidate == pole)
					{
						candidate->Release();
						powerPoles.erase(it);
						--powerPoleCount;
						break;
					}
				}
				cISCPropertyHolder *properties = occupant->AsPropertyHolder();
				int64_t cost = 0;
				cSCPropertyHelp::GetPropertyValue(properties, 0x9132de8, cost);
				infrastructureCost -= cost;
				isUpdateNeeded = true;
			}
			pole->Release();
		}
	}
	else if (type == 0x990b2ea)
	{
		cISC4PowerLineOccupant *powerLine;
		if (occupant->QueryInterface(0xc98f3b24, (void **)&powerLine))
		{
			if (!powerLine->IsPreview())
			{
				int x, z;
				powerLine->GetCell(reinterpret_cast<uint32_t &>(x), reinterpret_cast<uint32_t &>(z));
				cells.left = x;
				cells.right = x;
				cells.top = z;
				cells.bottom = z;
				ExpandRectToIncludeNeighborhood(cells);
				AddChangedCells(cells);
				isUpdateNeeded = true;
			}
			powerLine->Release();
		}
	}
	else if (type == 0xc772bf98)
	{
		cISC4NetworkOccupant *network = 0;
		if (occupant->QueryInterface(0xa821ef94, (void **)&network))
		{
			if (!network->HasNetworkFlag(0x80000000) && network->HasNetworkFlag(0x40000))
			{
				int x, z;
				network->GetOccupiedCell(reinterpret_cast<uint32_t &>(x), reinterpret_cast<uint32_t &>(z));
				cells.left = x;
				cells.right = x;
				cells.top = z;
				cells.bottom = z;
				AddChangedCells(cells);
				isUpdateNeeded = true;
			}
			network->Release();
		}
	}
	else if (type == 0x278128a0)
	{
		sBoundingBox_006EBF60 box;
		occupant->GetBoundingBox(&box.minCorner, &box.maxCorner);
		float centerZ = (box.minCorner.z + box.maxCorner.z) * 0.5f;
		float centerX = (box.minCorner.x + box.maxCorner.x) * 0.5f;
		int cellX = (int)(centerX / city->CellWidthX());
		int cellZ = (int)(centerZ / city->CellWidthZ());
		cISCPropertyHolder *properties = occupant->AsPropertyHolder();
		uint32_t consumed = 0;
		uint32_t produced = 0;
		cSCPropertyHelp::GetPropertyValue(properties, 0x27812854, consumed);
		cSCPropertyHelp::GetPropertyValue(properties, 0x27812852, produced);
		if (consumed > 0 && consumed > produced)
		{
			consumptionMap[cellX][cellZ] -= (int16_t)consumed;
			if (consumed > 0)
			{
				if (--consumerCount < 0)
					consumerCount = 0;
				monthlyRequirement -= consumed;
				if (monthlyRequirement < 0)
					monthlyRequirement = 0;
			}
		}
		occupant->GetBoundingCityCells(cells);
		ExpandRectToIncludeNeighborhood(cells);
		AddChangedCells(cells);
		cISC4BudgetSimulator *budget = gBudgetSimulator_00B43D64;
		cISC4BudgetSimulator::BudgetItem entry;
		if (budget->GetBudgetItemForPurpose(properties, 0xca58e540, entry))
		{
			cISC4DepartmentBudget *department = budget->GetDepartmentBudget(entry.department);
			if (department)
			{
				cISC4LineItem *lineItem = department->GetLineItem(entry.lineItem);
				if (lineItem)
				{
					department->RemoveLocallyFundedObject(properties, 0xca58e540);
					lineItem->SetSecondaryInfoField(lineItem->GetSecondaryInfoField() - 1);
				}
			}
		}
		for (std::list<PowerPlantNode>::iterator it = powerPlants.begin(), last = powerPlants.end(); it != last; ++it)
		{
			if (it->plant == occupant)
			{
				int powerType = 0;
				cSCPropertyHelp::GetPropertyValue(properties, 0x27812853, powerType);
				it->plant->Release();
				powerPlants.erase(it);
				--powerPlantCountByType[powerType];
				--powerPlantCount;
				isUpdateNeeded = true;
				break;
			}
		}
	}
}
#pragma code_seg()
