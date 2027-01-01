#include <list>
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cISC4HistoryWarehouse.h"
#include "cISC4LineItem.h"
#include "cISC4NeighborDeal.h"
#include "cISC4NeighborsSimulator.h"
#include "cRZAutoRefCount.h"
#include "cSC4PollutionSimulator.h"

// The list of the headers with the allocator of the game written out: the original expands its calls here.
typedef std::list<cRZAutoRefCount<cISC4NeighborDeal>, cGZAllocatorServiceSTLAllocator<cRZAutoRefCount<cISC4NeighborDeal> > > tDealList_006E7B60;

extern cISC4HistoryWarehouse *gHistory_006E7B60;              // 0xB43DC0
extern cISC4NeighborsSimulator *gNeighborsSimulator_006E7B60;   // 0xB43D8C

#pragma code_seg(".text$006E7B60")
void cSC4PollutionSimulator::DoMonthlySimulation()
{
    tDealList_006E7B60 deals;
    neighborsSimulator->FindDeals(0x4773ffe5, reinterpret_cast<std::list<cRZAutoRefCount<cISC4NeighborDeal> > &>(deals));
    while (!deals.empty()) {
        deals.front()->SetAmountUsed(0);
        deals.pop_front();
    }
    deals.clear();
    neighborsSimulator->FindDeals(0x4773ffe4, reinterpret_cast<std::list<cRZAutoRefCount<cISC4NeighborDeal> > &>(deals));
    int64_t total = 0;
    while (!deals.empty()) {
        cISC4NeighborDeal *deal = deals.front();
        deal->SetAmountUsed(0);
        total += deal->GetAmount();
        deals.pop_front();
    }
    int64_t expenses = (int64_t)((garbageConvertedToEnergy + garbageLandfilled + total + garbageIncinerated) * garbageCost);
    departmentBudget->GetLineItem(0x14)->SetFullExpenses(expenses);
    lastGarbageRecycled = garbageRecycled;
    lastGarbageAbducted = garbageAbducted;
    lastGarbageProduced = garbageProduced;
    lastGarbageImported = garbageImported;
    lastGarbageExported = garbageExported;
    lastGarbageIncinerated = garbageIncinerated;
    lastGarbageConvertedToEnergy = garbageConvertedToEnergy;
    lastGarbageExpenses = expenses;
    lastGarbageLandfilled = garbageLandfilled;
    cISC4HistoryWarehouse *history = gHistory_006E7B60;
    history->RecordHistoryData(0xea110158, (int)garbageProduced);
    history->RecordHistoryData(0x8ab2f258, (int)garbageImported);
    history->RecordHistoryData(0x6ab2f260, (int)garbageExported);
    history->RecordHistoryData(0xea11016f, (int)garbageRecycled);
    history->RecordHistoryData(0xea110197, (int)garbageIncinerated);
    history->RecordHistoryData(0xea1101a1, (int)garbageConvertedToEnergy);
    history->RecordHistoryData(0xea1101aa, (int)garbageLandfilled);
    garbageRecycled = 0.0;
    garbageProduced = 0;
    garbageImported = 0;
    garbageExported = 0;
    garbageIncinerated = 0;
    garbageConvertedToEnergy = 0;
    garbageLandfilled = 0;
    garbageAbducted = 0;
    garbageExportLimit = 0;
    AgeOccupantList(waterTreatmentPlants, 0x28ecf510, 0xc8ebd131);
    AgeOccupantList(incinerators, 0xe8ecf641, 0xa8ebcf0c);
    AgeOccupantList(recyclingCenters, 0, 0);
    ResetOccupantListCapacityUsedProperty(waterTreatmentPlants, 0x28ecf510, 0x8fcdb69);
    ResetOccupantListCapacityUsedProperty(incinerators, 0xe8ecf641, 0xa8fcdba8);
    ComputeWasteToEnergyListCurrentCapacity();
    ResetOccupantListCapacityUsedProperty(wasteToEnergyBuildings, 0x88ecf76c, 0x28fcdbb0);
    UpdatePollutionVisualEffect();
    gNeighborsSimulator_006E7B60->MarkDealsDirty();
}
#pragma code_seg()
