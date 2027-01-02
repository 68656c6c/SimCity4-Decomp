#include <algorithm>
#include "cISC4NeighborDeal.h"
#include "cISC4NeighborsSimulator.h"
#include "cISC4Occupant.h"
#include "cISC4OrdinanceSimulator.h"
#include "cISC4SimGrid.h"
#include "cISC4TrafficSimulator.h"
#include "cISC4ZoneManager.h"
#include "cISCPropertyHolder.h"
#include "cSC4PollutionSimulator.h"
#include "cSCPropertyHelp.h"

typedef std::list<cRZAutoRefCount<cISC4NeighborDeal>, cGZAllocatorServiceSTLAllocator<cRZAutoRefCount<cISC4NeighborDeal> > > tNeighborDealList;

// air, water and garbage factors of one zone type
struct tPollutionFactors
{
	float air, water, garbage;
};

extern SC4Percentage gNoPercentage_00B49BC4;   // 0%, kSC4PercentageZero in the Mac build

inline int RoundToInt(float value)
{
	value += 12582912.0f;
	return *(int *)&value - 0x4b400000;
}

#pragma code_seg(".text$006E7FD0")
// Daily pass: capacity and use of the water plants, incinerators and energy plants, neighbor deals, then the pollution of the next tractsPerDay cells.
void cSC4PollutionSimulator::DoDailySimulation()
{
	uint32_t waterCapacity = 0, waterPlantCount = 0;
	tOccupantList::iterator plant = waterTreatmentPlants.begin(), lastPlant = waterTreatmentPlants.end();
	for (; plant != lastPlant; ++plant, ++waterPlantCount)
	{
		cISC4Occupant *occupant = *plant;
		uint32_t capacity, used = 0;
		if (GetCurrentCapacity(0xc8ebd131, occupant, capacity) && cSCPropertyHelp::GetPropertyValue(occupant->AsPropertyHolder(), 0x28ecf510, used))
			waterCapacity += capacity >= used ? capacity - used : 0;
	}
	uint32_t waterLeft = waterCapacity;

	incineratorCapacity = 0;
	uint32_t incineratorFree = 0, incineratorCount = 0;
	plant = incinerators.begin();
	lastPlant = incinerators.end();
	for (; plant != lastPlant; ++plant, ++incineratorCount)
	{
		uint32_t total;
		if (GetCurrentCapacity(0xa8ebcf0c, *plant, total))
			incineratorCapacity += total;
		cISC4Occupant *occupant = *plant;
		uint32_t capacity, used = 0;
		if (GetCurrentCapacity(0xa8ebcf0c, occupant, capacity) && cSCPropertyHelp::GetPropertyValue(occupant->AsPropertyHolder(), 0xe8ecf641, used))
			incineratorFree += capacity >= used ? capacity - used : 0;
	}

	wasteToEnergyCapacity = 0;
	plant = wasteToEnergyBuildings.begin();
	lastPlant = wasteToEnergyBuildings.end();
	uint32_t incineratorLeft = incineratorFree;
	uint32_t energyCapacity = 0, energyPlantCount = 0;
	for (; plant != lastPlant; ++plant, ++energyPlantCount)
	{
		uint32_t total;
		if (GetCurrentCapacity(0x48ebd0b1, *plant, total))
			wasteToEnergyCapacity += total;
		cISC4Occupant *occupant = *plant;
		uint32_t capacity, used = 0;
		if (GetCurrentCapacity(0x48ebd0b1, occupant, capacity) && cSCPropertyHelp::GetPropertyValue(occupant->AsPropertyHolder(), 0x88ecf76c, used))
			energyCapacity += capacity >= used ? capacity - used : 0;
	}
	uint32_t energyLeft = energyCapacity;

	tNeighborDealList deals;
	tNeighborDealList::iterator it;
	int imported = 0;
	neighborsSimulator->FindDeals(0x4773ffe5, reinterpret_cast<std::list<cRZAutoRefCount<cISC4NeighborDeal> > &>(deals));
	for (it = deals.begin(); it != deals.end(); ++it)
	{
		cISC4NeighborDeal *deal = *it;
		float room = (float)(deal->GetAmount() - deal->GetAmountUsed());
		if (room > 0.0f)
		{
			int amount = RoundToInt(deal->GetAmount() * 0.1f);
			imported += amount;
			deal->SetAmountUsed(deal->GetAmountUsed() + amount);
			garbageImported += amount;
		}
	}
	neighborsSimulator->FindDeals(0x4773ffe4, reinterpret_cast<std::list<cRZAutoRefCount<cISC4NeighborDeal> > &>(deals));
	for (it = deals.begin(); it != deals.end(); ++it)
	{
		cISC4NeighborDeal *deal = *it;
		int room = deal->GetAmount() - deal->GetAmountUsed();
		if (room > 0)
		{
			int amount = RoundToInt(deal->GetAmount() * 0.1f);
			if (room < amount)
				amount = room;
			deal->SetAmountUsed(deal->GetAmountUsed() + amount);
			garbageExportLimit += amount;
		}
	}
	float garbage = (float)imported;
	imported = (int)(garbage - eatGarbage(garbage, incineratorLeft, energyLeft));
	AddToGarbageSupply(imported);

	float trafficFactor = ordinanceSimulator->GetCumulativeFactor(0x8a67e378, 0);
	tPollutionFactors decay;
	decay.air = ordinanceSimulator->GetCumulativeFactor(0x08f79b8e, 0);
	decay.water = ordinanceSimulator->GetCumulativeFactor(0xe8f79c8b, 0);
	decay.garbage = ordinanceSimulator->GetCumulativeFactor(0xe8f79c90, 0);
	tPollutionFactors zoneFactors[16];
	for (int zone = 0; zone < 16; ++zone)
	{
		zoneFactors[zone].air = ordinanceSimulator->GetCumulativeFactor(0x8a67e373, zone);
		zoneFactors[zone].water = ordinanceSimulator->GetCumulativeFactor(0x8a67e374, zone);
		zoneFactors[zone].garbage = ordinanceSimulator->GetCumulativeFactor(0x8a67e376, zone);
	}

	for (uint32_t cell = 0; cell < tractsPerDay; ++cell)
	{
		short air = std::max<short>(sourceGrids[0]->GetCellValue(currentCellX, currentCellZ), 0);
		short water = std::max<short>(sourceGrids[1]->GetCellValue(currentCellX, currentCellZ), 0);
		short trash = std::max<short>(sourceGrids[2]->GetCellValue(currentCellX, currentCellZ), 0);
		short radiation = std::max<short>(sourceGrids[3]->GetCellValue(currentCellX, currentCellZ), 0);
		air = (short)(air * decay.air);
		water = (short)(water * decay.water);
		trash = (short)(trash * decay.garbage);

		tPollutionFactors factors = { 0.0f, 0.0f, 0.0f };
		int landCells = 0;
		bool developed = false;
		for (int i = 0; i < 4; ++i)
		{
			int32_t x = currentCellX + (i & 1);
			int z = currentCellZ + (i >> 1);
			int zone = zoneManager->GetZoneType(x, z);
			if (zone != 14)
			{
				factors.air += zoneFactors[zone].air;
				factors.water += zoneFactors[zone].water;
				factors.garbage += zoneFactors[zone].garbage;
				++landCells;
				if (zone != 0)
					developed = true;
			}
		}
		if (developed)
			++developedTracts;
		if (landCells > 0)
		{
			float scale = 1.0f / landCells;
			factors.air *= scale;
			factors.water *= scale;
			factors.garbage *= scale;
			air = (short)(air * factors.air);
			water = (short)(water * factors.water);
			trash = (short)(trash * factors.garbage);
		}

		int airValue = air;
		int waterValue = water;
		for (int i = 0; i < 4; ++i)
		{
			int32_t x = currentCellX + (i & 1);
			int z = currentCellZ + (i >> 1);
			bool landfill = zoneManager->GetZoneType(x, z) == 14;
			int oldGarbage;
			GetGarbageValue(x, z, oldGarbage);
			airValue = (int)(trafficSimulator->GetAirPollutingTrafficMap()->GetCellValue(x, z) * trafficFactor * mTrafficAirFactor + airValue);
			if (!landfill)
			{
				float cellTrash = trash, cells = landCells;
				float produced = cellTrash / cells;
				garbageProduced += RoundToInt(produced);
				if (recyclingCenterEffect > gNoPercentage_00B49BC4 && produced > 0.0f)
				{
					float recycled = produced * recyclingCenterEffect;
					if (recycled > produced)
						recycled = produced;
					garbageRecycled += recycled;
					produced -= recycled;
				}
				float amount = oldGarbage + produced;
				SetGarbageValue(x, z, 0);
				if (totalGarbageUncollected >= (uint32_t)oldGarbage)
					totalGarbageUncollected -= oldGarbage;
				amount -= eatGarbage(amount, incineratorLeft, energyLeft);
				if (amount > 0.0f)
				{
					if (amount > 32767.0f)
					{
						amount -= 32767.0f;
						SetGarbageValue(x, z, 32767);
						totalGarbageUncollected += 32767;
					}
					else
					{
						int freeCapacity = garbageCapacity - garbageSupply;
						if (freeCapacity < 0 && amount < 32767.0f)
						{
							int returned = -freeCapacity;
							if (returned > RoundToInt(cellTrash / landCells))
								returned = trash == 0 ? 1 : RoundToInt(cellTrash / landCells);
							if (returned + amount > 32767.0f)
								returned = (int)(32767.0f - amount);
							AddToGarbageSupply(-returned);
							float added = (float)returned;
							SetGarbageValue(x, z, (int)(added + amount));
							totalGarbageUncollected = (uint32_t)(totalGarbageUncollected + added + amount);
						}
						else
						{
							SetGarbageValue(x, z, (int)amount);
							totalGarbageUncollected = (uint32_t)(totalGarbageUncollected + amount);
						}
						amount = 0.0f;   // all of it lies in the cell
					}
					if (amount > 0.0f)
						AddToGarbageSupply((int)amount);
				}
			}
		}

		waterProduced += waterValue;
		if (waterLeft > 0 && waterValue > 0)
		{
			int treated;
			if (lastWaterProduced > 0 && lastWaterTreated > 0 && waterLeft <= (uint32_t)lastWaterTreated)
			{
				treated = RoundToInt((float)lastWaterTreated / lastWaterProduced * waterValue);
				if (treated == 0)
					treated = 1;
			}
			else
				treated = waterLeft;
			if (treated > waterValue)
				treated = waterValue;
			if ((uint32_t)treated > waterLeft)
				treated = waterLeft;
			waterTreated += treated;
			waterValue -= treated;
			waterLeft -= treated;
		}
		totalWater += waterValue;
		totalAir += airValue;
		totalRadiation += radiation;

		if (airValue < 0)
			airValue = 0;
		else if (airValue > 32767)
			airValue = 32767;
		if (waterValue < 0)
			waterValue = 0;
		else if (waterValue > 32767)
			waterValue = 32767;

		int current;
		GetAirValue(currentCellX, currentCellZ, current);
		if (current < airValue)
		{
			uint32_t change = airValue - current;
			if (change > kMaxAirPollutionDelta)
				change = kMaxAirPollutionDelta;
			SetAirValue(currentCellX, currentCellZ, current + change);
		}
		else if (current > airValue)
		{
			uint32_t change = current - airValue;
			if (change > kMaxAirPollutionDelta)
				change = kMaxAirPollutionDelta;
			SetAirValue(currentCellX, currentCellZ, current - change);
		}

		GetWaterValue(currentCellX, currentCellZ, current);
		if (current < waterValue)
		{
			uint32_t change = waterValue - current;
			if (change > kMaxWaterPollutionDelta)
				change = kMaxWaterPollutionDelta;
			SetWaterValue(currentCellX, currentCellZ, current + change);
		}
		else if (current > waterValue)
		{
			uint32_t change = current - waterValue;
			if (change > kMaxWaterPollutionDelta)
				change = kMaxWaterPollutionDelta;
			int value = current - change;
			if (value == 0)
			{
				// the last bit of pollution stays while a neighbour cell is polluted
				bool clean = true;
				int neighbor;
				if (currentCellX > 0)
				{
					GetWaterValue(currentCellX - 1, currentCellZ, neighbor);
					if (neighbor > 1)
						clean = false;
				}
				if (currentCellZ > 0 && clean)
				{
					GetWaterValue(currentCellX, currentCellZ - 1, neighbor);
					if (neighbor > 1)
						clean = false;
				}
				if (currentCellX < sourceGrids[0]->GetTractCountX() - 1 && clean)
				{
					GetWaterValue(currentCellX + 1, currentCellZ, neighbor);
					if (neighbor > 1)
						clean = false;
				}
				if (currentCellZ < sourceGrids[0]->GetTractCountZ() - 1 && clean)
				{
					GetWaterValue(currentCellX, currentCellZ + 1, neighbor);
					if (neighbor > 1)
						clean = false;
				}
				if (!clean)
					value = 1;
			}
			SetWaterValue(currentCellX, currentCellZ, value);
		}

		if (tractIterator.IsFinished())
		{
			tractIterator.Reset(true);
			EndOfCycle();
		}
		int nextX, nextZ;
		tractIterator.GetNext(&nextX, &nextZ);
		currentCellX = nextX * 2;
		currentCellZ = nextZ * 2;
	}

	int freeCapacity = garbageCapacity - garbageSupply;
	if (freeCapacity < 0)
	{
		int excess = -freeCapacity;
		int taken = (int)eatGarbage((float)excess, incineratorLeft, energyLeft);
		excess -= taken;
		if ((uint32_t)excess > kMaxGarbageOnValve)
			taken += excess - kMaxGarbageOnValve;
		AddToGarbageSupply(-taken);
	}

	if (uint32_t used = waterCapacity - waterLeft)
		SetOccupantListUsedCapacity(waterTreatmentPlants, 0xc8ebd131, 0x28ecf510, waterCapacity, used, waterPlantCount);
	if (uint32_t used = incineratorFree - incineratorLeft)
		SetOccupantListUsedCapacity(incinerators, 0xa8ebcf0c, 0xe8ecf641, incineratorFree, used, incineratorCount);
	if (uint32_t used = energyCapacity - energyLeft)
		SetOccupantListUsedCapacity(wasteToEnergyBuildings, 0x48ebd0b1, 0x88ecf76c, energyCapacity, used, energyPlantCount);
	CalcMaintenanceCosts(waterTreatmentPlants);
	CalcMaintenanceCosts(incinerators);
	CalcMaintenanceCosts(recyclingCenters);
}
#pragma code_seg()
