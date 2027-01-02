#include <list>
#include <vector>
#include "cISC4BudgetSimulator.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4City.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4LineItem.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cISC4PowerLineOccupant.h"
#include "cISC4PowerPoleOccupant.h"
#include "cS3DVector3.h"
#include "cSC4PowerSimulator.h"
#include "cSCPropertyHelp.h"
#include "SC4Rect.h"

struct cS3DBoundingBox_006ECC50
{
	cS3DVector3 minimum, maximum;
	cS3DBoundingBox_006ECC50() : minimum(1.0f, 1.0f, 1.0f), maximum(0.0f, 0.0f, 0.0f) {}
};

extern cISC4LotManager *gLotManager_00B43D08;
extern cISC4BudgetSimulator *gBudgetSimulator_00B43D64;

#pragma code_seg(".text$006ECC50")
void cSC4PowerSimulator::DoOccupantInserted(cISC4Occupant *occupant)
{
	if (!isActive)
		return;
	uint32_t type = occupant->GetType();
	SC4Rect<int32_t> cells;
	if (type == 0x2890d4de)
	{
		cISC4PowerPoleOccupant *pole;
		if (occupant->QueryInterface(0xa8c86142, (void **)&pole))
		{
			if (!pole->IsPreview())
			{
				int x, z;
				pole->GetCell(x, z);
				cells.right = cells.left = x;
				cells.bottom = cells.top = z;
				ExpandRectToIncludeNeighborhood(cells);
				SetWireBits(cells);
				powerPoles.push_back(pole);
				++powerPoleCount;
				cISCPropertyHolder *properties = occupant->AsPropertyHolder();
				int64_t cost = 0;
				cSCPropertyHelp::GetPropertyValue(properties, 0x09132de8, cost);
				infrastructureCost += cost;
				isUpdateNeeded = true;
			}
			else
				pole->Release();
		}
	}
	else if (type == 0x0990b2ea)
	{
		cISC4PowerLineOccupant *line;
		if (occupant->QueryInterface(0xc98f3b24, (void **)&line))
		{
			if (!line->IsPreview())
			{
				int x, z;
				line->GetCell(reinterpret_cast<uint32_t &>(x), reinterpret_cast<uint32_t &>(z));
				cells.right = cells.left = x;
				cells.bottom = cells.top = z;
				ExpandRectToIncludeNeighborhood(cells);
				SetWireBits(cells);
				isUpdateNeeded = true;
			}
			line->Release();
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
				cells.right = cells.left = x;
				cells.bottom = cells.top = z;
				SetWireBits(cells);
				isUpdateNeeded = true;
			}
			network->Release();
		}
	}
	else if (type == 0x278128a0)
	{
		cS3DBoundingBox_006ECC50 box;
		cISCPropertyHolder *properties = occupant->AsPropertyHolder();
		occupant->GetBoundingBox(&box.minimum, &box.maximum);
		float centerZ = (box.minimum.z + box.maximum.z) * 0.5f;
		float centerX = (box.minimum.x + box.maximum.x) * 0.5f;
		int x = (int)(centerX / city->CellWidthX());
		int z = (int)(centerZ / city->CellWidthZ());
		occupant->GetBoundingCityCells(cells);
		ExpandRectToIncludeNeighborhood(cells);
		SetWireBits(cells);

		uint32_t consumed = 0;
		uint32_t produced = 0;
		cSCPropertyHelp::GetPropertyValue(properties, 0x27812854, consumed);
		cSCPropertyHelp::GetPropertyValue(properties, 0x27812852, produced);
		if (consumed > 0 && consumed > produced)
		{
			consumptionMap[x][z] += (int16_t)consumed;
			if (consumed > 0)
			{
				++consumerCount;
				monthlyRequirement += consumed;
				if (IsPowered(x, z))
				{
					cISC4Lot *lot = gLotManager_00B43D08->GetOccupantLot(occupant);
					if (lot)
						lot->SetHasPower(1);
				}
			}
		}
		if (produced > 0 && produced > consumed)
		{
			int powerType = 0;
			cSCPropertyHelp::GetPropertyValue(properties, 0x27812853, powerType);
			{
				PowerPlantNode node;
				node.plant = occupant;
				node.state = 0;
				occupant->AddRef();
				powerPlants.push_back(node);
			}
			++powerPlantCount;
			++powerPlantCountByType[powerType];
			isUpdateNeeded = true;

			{
				cISC4BudgetSimulator::BudgetItem cost;
				cISC4BudgetSimulator *budget = gBudgetSimulator_00B43D64;
				cISC4BuildingOccupant *building;
				if (budget->GetBudgetItemForPurpose(properties, 0xca58e540, cost) && occupant->QueryInterface(0x87dda3a9, (void **)&building))
				{
					cISC4DepartmentBudget *department = budget->GetDepartmentBudget(cost.department);
					if (cost.lineItem == 0)
					{
						cost.lineItem = building->GetBuildingType();
						budget->ChangeBudgetItemLine(properties, cost.index, cost.lineItem);
					}
					if (cost.lineItem != 0)
					{
						cISC4LineItem *item = department->GetLineItem(cost.lineItem);
						if (!item)
						{
							item = department->CreateLineItemForBuildingType(cost.lineItem, 1);
							item->SetDisplayFlag(2, 1);
						}
						department->AddLocallyFundedObject(properties, 0xca58e540);
						item->SetSecondaryInfoField(item->GetSecondaryInfoField() + 1);
						cSCPropertyHelp::SetPropertyValue(properties, 0x2a58d350, cost.cost);
					}
					building->Release();
				}
			}
		}
	}
}
#pragma code_seg()
