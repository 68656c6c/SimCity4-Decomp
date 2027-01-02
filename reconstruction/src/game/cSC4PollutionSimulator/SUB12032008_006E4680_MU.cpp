#include "cIGZVariant.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISC4SimGrid.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cS3DVector3.h"
#include "cSC4PollutionSimulator.h"
#include "cSCPropertyHelp.h"

extern cISC4City *gCity_00B43CEC;
extern cISC4BudgetSimulator *gBudgetSimulator_00B43D64;
extern int32_t gNoEdgeAmounts_00B4A598[4];   // for buildings without the property; default_outer_values in the Mac build (a candidate)

// Adds a value to the tracts around one: amount in the middle, edge at the radius.
void AddRadiusEffect(std::vector<std::vector<short> > &tracts, int countX, int countZ, int tractX, int tractZ, float radius, float amount, float edge);   // 0x005E4500

template <class T> __forceinline T Clamp(T value, T low, T high) { if (value < low) return low; if (value > high) return high; return value; }

#pragma code_seg(".text$006E4680")
// Adds or removes the pollution around a building, and the building in the lists of plants.
void cSC4PollutionSimulator::DoOccupantChanged(cISC4Occupant *occupant, bool isAdded)
{
	cS3DVector3 corner;
	cISCPropertyHolder *holder = occupant->AsPropertyHolder();
	bool isIgnored = false;
	if (cSCPropertyHelp::GetPropertyValue(holder, 0x29244db, isIgnored) && isIgnored)
		return;
	const cISCProperty *pollution = holder->GetProperty(0x27812851);
	if (pollution)
	{
		const int32_t *amounts = pollution->GetPropertyValue()->RefSint32();
		const int32_t *edgeAmounts = gNoEdgeAmounts_00B4A598;
		const cISCProperty *edge = holder->GetProperty(0xaa5832f3);
		if (edge)
			edgeAmounts = edge->GetPropertyValue()->RefSint32();
		cS3DVector3 position;
		{
			int firstX, firstZ, lastX, lastZ;
			{
				cS3DVector3 farCorner;
				occupant->GetBoundingBox(&corner, &farCorner);
				city->PositionToCell(corner.x, corner.z, firstX, firstZ);
				city->PositionToCell(farCorner.x, farCorner.z, lastX, lastZ);
			}
			int cityX = gCity_00B43CEC->CellCountX();
			int cityZ = gCity_00B43CEC->CellCountZ();
			firstX = Clamp(firstX, 0, cityX - 1);
			lastX = Clamp(lastX, 0, cityX - 1);
			firstZ = Clamp(firstZ, 0, cityZ - 1);
			lastZ = Clamp(lastZ, 0, cityZ - 1);
			int delta = isAdded ? amounts[2] : -amounts[2];
			int shift = sourceGrids[2]->GetTractShift();
			for (int x = firstX; x <= lastX; x++)
			{
				for (int z = firstZ; z <= lastZ; z++)
				{
					short before = sourceGrids[2]->GetCellValue(x, z);
					int value = before + delta;
					sourceGrids[2]->SetTractValue(x >> shift, z >> shift, value);
				}
			}
		}
		{
			float defaultRadii[4];
			hasGarbageChanged = true;
			occupant->GetPosition(&position);
			const float *radii = defaultRadii;
			defaultRadii[0] = 2.5f;
			defaultRadii[1] = 1.5f;
			defaultRadii[2] = 0.5f;
			defaultRadii[3] = 4.0f;
			const cISCProperty *radiiProperty = holder->GetProperty(0x68ee9764);
			if (radiiProperty)
				radii = radiiProperty->GetPropertyValue()->RefFloat32();
			for (int i = 0; i < 4; i++)
			{
				if (radii[i] > 0.0f)
				{
					int countX = sourceGrids[i]->GetTractCountX();
					int countZ = sourceGrids[i]->GetTractCountZ();
					int tractX, tractZ;
					sourceGrids[i]->PositionToTract(position.x, position.z, tractX, tractZ);
					sourceGrids[i]->GetTractSize();   // the result is not used
					int edgeAmount = isAdded ? edgeAmounts[i] : -edgeAmounts[i];
					int amount = isAdded ? amounts[i] : -amounts[i];
					AddRadiusEffect(sourceGrids[i]->GetGridData(), countX, countZ, tractX, tractZ, radii[i], (float)amount, (float)edgeAmount);
				}
			}
		}
	}
	if (holder->GetProperty(0xc8ebd131))
	{
		AddOrRemoveOccupant(waterTreatmentPlants, occupant, isAdded);
		if (isAdded)
		{
			holder->AddProperty(0x28ecf510, (void *)0, 1, false);
			cSCPropertyHelp::SetPropertyValue(holder, 0x28ecf510, (int32_t)0);
			holder->AddProperty(0x8fcdb69, (void *)0, 1, false);
			cSCPropertyHelp::SetPropertyValue(holder, 0x8fcdb69, (uint32_t)0);
		}
	}
	if (holder->GetProperty(0xa8ebcf0c))
	{
		AddOrRemoveOccupant(incinerators, occupant, isAdded);
		if (isAdded)
		{
			holder->AddProperty(0xe8ecf641, (void *)0, 1, false);
			cSCPropertyHelp::SetPropertyValue(holder, 0xe8ecf641, (int32_t)0);
			holder->AddProperty(0xa8fcdba8, (void *)0, 1, false);
			cSCPropertyHelp::SetPropertyValue(holder, 0xa8fcdba8, (uint32_t)0);
		}
	}
	const cISCProperty *power = holder->GetProperty(0x48ebd0b1);
	if (power)
	{
		uint32_t capacity = const_cast<cIGZVariant *>(power->GetPropertyValue())->AsUint32();
		AddOrRemoveOccupant(wasteToEnergyBuildings, occupant, isAdded);
		if (isAdded)
		{
			holder->AddProperty(0x88ecf76c, (void *)0, 1, false);
			cSCPropertyHelp::SetPropertyValue(holder, 0x88ecf76c, (int32_t)0);
			holder->AddProperty(0x28fcdbb0, (void *)0, 1, false);
			cSCPropertyHelp::SetPropertyValue(holder, 0x28fcdbb0, (uint32_t)0);
			uint32_t maxOutput;
			if (cSCPropertyHelp::GetPropertyValue(holder, 0x27812852, maxOutput))
			{
				holder->AddProperty(0x8fd1613, (void *)0, 1, false);
				cSCPropertyHelp::SetPropertyValue(holder, 0x8fd1613, maxOutput);
				holder->AddProperty(0x27812852, (uint32_t)0, false);
			}
			wasteToEnergyCapacity += capacity;
		}
		else
		{
			wasteToEnergyCapacity -= capacity;
		}
		if ((int32_t)wasteToEnergyCapacity < 0)
			wasteToEnergyCapacity = 0;
	}
	if (holder->GetProperty(0x88ed1059))
	{
		AddOrRemoveOccupant(recyclingCenters, occupant, isAdded);
		recyclingCenterCount = recyclingCenters.size();
	}
	cISC4BudgetSimulator *budget = gBudgetSimulator_00B43D64;
	cISC4BudgetSimulator::BudgetItem item;
	if (budget->GetBudgetItemForPurpose(holder, 0xca58edc7, item) && item.lineItem == 10)
	{
		if (isAdded)
			budget->AddBudgetItemToBudget(holder, item.index);
		else
			budget->RemoveBudgetItemFromBudget(holder, item.index);
		cSCPropertyHelp::SetPropertyValue(holder, 0x2a58d350, item.cost);
	}
}
#pragma code_seg()
