#include <list>
#include <new>
#include <stddef.h>
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"
#include "cIGZMessageServer2.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4HistoryWarehouse.h"
#include "cISC4LineItem.h"
#include "cISC4NeighborConnection.h"
#include "cISC4NeighborDeal.h"
#include "cISC4NeighborsSimulator.h"
#include "cISC4Occupant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cRZAutoRefCount.h"
#include "cRZMessage2Standard.h"
#include "cS3DVector3.h"
#include "cSC4PowerSimulator.h"
#include "cSCPropertyHelp.h"
#include "SC4Percentage.h"
#include "SC4Rect.h"

cIGZFramework *RZGetFramework();
struct AllocHold_006EE960 { cIGZAllocatorService *p; ~AllocHold_006EE960(); };   // 0x411870
extern cIGZAllocatorService *gPowerListAllocService_006EE960;   // 0xB20D58

template <class T> class PowerListAlloc_006EE960
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef PowerListAlloc_006EE960<U> other; };
	PowerListAlloc_006EE960() {}
	PowerListAlloc_006EE960(const PowerListAlloc_006EE960 &) {}
	template <class U> PowerListAlloc_006EE960(const PowerListAlloc_006EE960<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	static cIGZAllocatorService *Service_006EE960()
	{
		if (gPowerListAllocService_006EE960 == 0)
		{
			AllocHold_006EE960 hold;
			hold.p = 0;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&hold.p);
			gPowerListAllocService_006EE960 = hold.p;
		}
		return gPowerListAllocService_006EE960;
	}
	T *allocate(size_type n, const void * = 0) { return (T *)Service_006EE960()->Allocate(n * sizeof(T)); }
	void deallocate(T *p, size_type) { Service_006EE960()->Deallocate(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const PowerListAlloc_006EE960<T> &, const PowerListAlloc_006EE960<U> &) { return true; }
template <class T, class U> inline bool operator!=(const PowerListAlloc_006EE960<T> &, const PowerListAlloc_006EE960<U> &) { return false; }

extern cIGZAllocatorService *gOccupantListAllocService_006EE960;   // 0xB207DC

template <class T> class OccupantListAlloc_006EE960
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef OccupantListAlloc_006EE960<U> other; };
	OccupantListAlloc_006EE960() {}
	OccupantListAlloc_006EE960(const OccupantListAlloc_006EE960 &) {}
	template <class U> OccupantListAlloc_006EE960(const OccupantListAlloc_006EE960<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	static cIGZAllocatorService *Service_006EE960()
	{
		if (gOccupantListAllocService_006EE960 == 0)
		{
			AllocHold_006EE960 hold;
			hold.p = 0;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&hold.p);
			gOccupantListAllocService_006EE960 = hold.p;
		}
		return gOccupantListAllocService_006EE960;
	}
	T *allocate(size_type n, const void * = 0) { return (T *)Service_006EE960()->Allocate(n * sizeof(T)); }
	void deallocate(T *p, size_type) { Service_006EE960()->Deallocate(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const OccupantListAlloc_006EE960<T> &, const OccupantListAlloc_006EE960<U> &) { return true; }
template <class T, class U> inline bool operator!=(const OccupantListAlloc_006EE960<T> &, const OccupantListAlloc_006EE960<U> &) { return false; }

extern cISC4BudgetSimulator *gBudgetSimulator_00B43D64;

void SendUIMessage_006EE960(uint32_t type, int a, int b, int c, int d, int e);                    // 0x005F98C0
void Bit1_Clear(uint32_t *bits, int32_t width);                                            // 0x00603E00

// the constructor calls at 0x00421A90 push no allocator argument, so the list type has its own default constructor
class DealList_006EE960 : public std::list<cRZAutoRefCount<cISC4NeighborDeal>, PowerListAlloc_006EE960<cRZAutoRefCount<cISC4NeighborDeal> > > {};
typedef std::list<cRZAutoRefCount<cISC4NeighborConnection>, OccupantListAlloc_006EE960<cRZAutoRefCount<cISC4NeighborConnection> > > ConnectionList_006EE960;

extern cISC4City *gCity_00B43CEC;
extern cISC4HistoryWarehouse *gHistoryWarehouse_00B43DC0;
extern cISC4NeighborsSimulator *gNeighborsSimulator_00B43D8C;

extern cIGZMessageServer2 *gMessageServer_00B43CCC;

enum { kPeriods = 12, kFields = 10 };
enum { kStateStart, kStatePlants, kStateConsumers, kStateRecord, kStateIdle };

extern SC4Percentage gFullPercentage_00B4A5B0;

// what cISC4NeighborsSimulator.h declares
typedef std::list<cRZAutoRefCount<cISC4NeighborDeal> > StandardDealList;
typedef std::list<cRZAutoRefCount<cISC4NeighborConnection> > StandardConnectionList;

#pragma code_seg(".text$006EE960")
void cSC4PowerSimulator::DoIdle(uint32_t)
{
	cISC4HistoryWarehouse *history = gHistoryWarehouse_00B43DC0;
	if (!areConnectionsReady)
		return;
	if (hasChangedCells)
	{
		ResetWireBits(changedCells);
		UpdateWireBits(changedCells, 0);
		hasChangedCells = false;
	}
	DealList_006EE960::iterator it;   // one iterator for the deal loops of all states: they share a stack slot
	switch (step)
	{
	case kStateIdle:
		if (isUpdateNeeded)
		{
			step = kStateStart;
			isUpdateNeeded = false;
		}
		break;

	case kStateStart:
	{
		if (++currentMonth >= kPeriods)
			currentMonth = 0;
		for (int i = 0; i < kFields; ++i)
		{
			annualConsumption[i] -= monthlyConsumptionByPowerType[currentMonth][i];
			monthlyConsumptionByPowerType[currentMonth][i] = 0;
		}
		{
			DealList_006EE960 deals;
			neighborsSimulator->FindDeals(0x4773ffe0, reinterpret_cast<StandardDealList &>(deals));
			for (it = deals.begin(); it != deals.end(); ++it)
				(*it)->SetAmountUsed(0);
			DealList_006EE960 importDeals;
			neighborsSimulator->FindDeals(0x4773ffe1, reinterpret_cast<StandardDealList &>(importDeals));
			for (it = importDeals.begin(); it != importDeals.end(); ++it)
				(*it)->SetAmountUsed(0);
			ConnectionList_006EE960 connections;
			neighborsSimulator->GetConnectionsOfType(4, reinterpret_cast<StandardConnectionList &>(connections));
			for (ConnectionList_006EE960::iterator it = connections.begin(); it != connections.end(); ++it)
				(*it)->SetVisitedThisCycle(0);
		}
		currentProduction = 0;
		currentConsumption = 0;
		currentExport = 0;
		currentImport = 0;
		currentDemand = 0;
		poweredConsumerCount = 0;
		unpoweredConsumerCount = 0;
		for (std::list<PowerPlantNode>::iterator it = powerPlants.begin(); it != powerPlants.end(); ++it)
			(*it).state = 0;
		Bit1_Clear(newPoweredBits, city->CellCountX());
		hasPoweredGridChanged = false;
		step = kStatePlants;
		break;
	}

	case kStatePlants:
	{
		__int64 totalCost = infrastructureCost;
		__int64 cost;
		float costFactor;
		int baseCost;
		float funding;
		std::list<PowerPlantNode>::iterator end = powerPlants.end();
		for (std::list<PowerPlantNode>::iterator it = powerPlants.begin(); it != end; ++it)
		{
			if ((*it).state == 0)
			{
				cS3DVector3 position;
				(*it).plant->GetPosition(&position);
				int cellX, cellZ;
				PositionToCell(position.x, position.z, cellX, cellZ);
				UpdatePowerGrid(cellX, cellZ);
			}
			cost = 0;
			costFactor = 0.0f;
			baseCost = 0;
			funding = 0.0f;
			cISCPropertyHolder *holder = (*it).plant->AsPropertyHolder();
			cSCPropertyHelp::GetPropertyValue(holder, 0xc910b4ce, costFactor);
			cSCPropertyHelp::GetPropertyValue(holder, 0x2a58d350, cost);
			cSCPropertyHelp::GetPropertyValue(holder, 0x08d9763d, baseCost);
			cSCPropertyHelp::GetPropertyValue(holder, 0xc910b4cf, funding);
			__int64 plantCost = (__int64)(baseCost * costFactor);
			cISCProperty *curveProperty = holder->GetProperty(0x0911e2e7);
			if (curveProperty)
			{
				cSC4ResponseCurve curve;
				curve.SetResponseCurveData(curveProperty);
				cost = (__int64)(curve.GetOutputValue(funding) * cost);
				cISC4BudgetSimulator *budget = gBudgetSimulator_00B43D64;
				cISC4BudgetSimulator::BudgetItem item;
				if (budget->GetBudgetItemForPurpose(holder, 0xca58e540, item) && cost != item.cost)
				{
					cISC4DepartmentBudget *department = budget->GetDepartmentBudget(item.department);
					if (department)
					{
						department->SetLocalFullFunding(holder, cost, 0xca58e540);
						budget->ChangeBudgetItemCost(holder, item.index, cost);
					}
				}
			}
			totalCost += plantCost;
		}
		departmentBudget->GetLineItem(1)->SetFullExpenses(totalCost);
		if (isNewMonth)
		{
			overworkedPowerPlantCount = 0;
			agedPowerPlantCount = 0;
			distressedPowerPlantCount = 0;
			isNewMonth = false;
			for (std::list<PowerPlantNode>::iterator it = powerPlants.begin(); it != end; ++it)
				AgePowerPlant((*it).plant);
		}
		step = kStateConsumers;
		break;
	}

	case kStateConsumers:
	{
		{
			DealList_006EE960 deals;
			deals.clear();
			neighborsSimulator->FindDeals(0x4773ffe0, reinterpret_cast<StandardDealList &>(deals));
			for (it = deals.begin(); it != deals.end(); ++it)
			{
				cISC4NeighborDeal *deal = *it;
				cISC4RegionalCity *city = deal->GetCityOnOtherSideOfConnection();
				if (deal->GetAmountUsed() < deal->GetAmount())
				{
					cISC4NeighborConnection *connection = neighborsSimulator->FindUnvisitedConnection(4, city);
					while (connection)
					{
						connection->SetVisitedThisCycle(1);
						cISC4NeighborConnection *otherSide = neighborsSimulator->FindConnectionOnOtherSide(connection);
						if (otherSide && otherSide->GetIsActive())
						{
							int x, z;
							get_connection_cell(connection, x, z);
							UpdatePowerGrid(x, z);
						}
						connection = neighborsSimulator->FindUnvisitedConnection(4, city);
					}
				}
			}
		}
		uint32_t *bits = poweredBits;
		poweredBits = newPoweredBits;
		newPoweredBits = bits;
		UpdatePoweredLots();
		if (hasPoweredGridChanged)
		{
			cIGZMessageServer2 *server = gMessageServer_00B43CCC;
			cRZMessage2Standard *message = new cRZMessage2Standard;
			message->AddRef();
			message->SetType(0x6a07c2ee);
			server->MessagePost(message, 0);
			message->Release();
		}
		step = kStateRecord;
		break;
	}

	case kStateRecord:
	{
		monthlyProduction = currentProduction;
		monthlyConsumption = currentConsumption;
		monthlyImport = currentImport;
		monthlyExport = currentExport;
		monthlyDemand = currentDemand;
		history->RecordHistoryData(0xaa11f7ce, currentProduction);
		history->RecordHistoryData(0x0ab2f224, currentImport);
		history->RecordHistoryData(0x4ab2f236, currentExport);
		history->RecordHistoryData(0xaa11f7d2, (int)((currentConsumption - currentExport) * consumptionFactor.value));
		history->RecordHistoryData(0xaa11f7d5, (int)(currentDemand * consumptionFactor.value));
		history->RecordHistoryData(0xaa11f7d8, currentProduction - currentConsumption);
		{
			DealList_006EE960 importDeals;
			neighborsSimulator->FindDeals(0x4773ffe1, reinterpret_cast<StandardDealList &>(importDeals));
			for (it = importDeals.begin(); it != importDeals.end(); ++it)
			{
				cISC4NeighborDeal *importDeal = *it;
				if (importDeal->GetAmountUsed() < importDeal->GetAmount())
					importDeal->SetFlags(0x20, true);
			}
		}
		gNeighborsSimulator_00B43D8C->MarkDealsDirty();
		__int64 expenses = budgetSimulator->GetFunding(departmentBudget);
		if (currentConsumption > 0)
			history->RecordHistoryData(0xaa11f7dc, (int)(expenses / currentConsumption));
		if (consumerCount > 0)
			history->RecordHistoryData(0xaa11fb59, (int)((1.0 - (float)poweredConsumerCount / consumerCount) * 100.0));
		else
			history->RecordHistoryData(0xaa11fb59, 0);
		history->RecordHistoryData(0xaa120d5e, monthlyConsumptionByPowerType[currentMonth][1]);
		history->RecordHistoryData(0xaa120d61, monthlyConsumptionByPowerType[currentMonth][2]);
		history->RecordHistoryData(0xaa120d63, monthlyConsumptionByPowerType[currentMonth][3]);
		history->RecordHistoryData(0xaa120d65, monthlyConsumptionByPowerType[currentMonth][4]);
		history->RecordHistoryData(0xaa120d66, monthlyConsumptionByPowerType[currentMonth][5]);
		history->RecordHistoryData(0xaa120d68, monthlyConsumptionByPowerType[currentMonth][6]);
		history->RecordHistoryData(0xaa120d6a, monthlyConsumptionByPowerType[currentMonth][7]);
		history->RecordHistoryData(0xaa120d6b, monthlyConsumptionByPowerType[currentMonth][8]);
		history->RecordHistoryData(0xaa120d6d, monthlyConsumptionByPowerType[currentMonth][9]);
		for (int i = 0; i < kFields; ++i)
			annualConsumption[i] += monthlyConsumptionByPowerType[currentMonth][i];
		if (currentProduction <= currentConsumption)
			reserve = gFullPercentage_00B4A5B0;
		else
			reserve = (float)((currentProduction - currentConsumption) / currentProduction);
		unpoweredConsumerCount = consumerCount - poweredConsumerCount;
		if (unpoweredConsumerCount < 0)
			unpoweredConsumerCount = 0;
		{
			ConnectionList_006EE960 connections;
			neighborsSimulator->GetConnectionsOfType(4, reinterpret_cast<StandardConnectionList &>(connections));
			for (ConnectionList_006EE960::iterator it = connections.begin(); it != connections.end(); ++it)
			{
				int x, z;
				cISC4NeighborConnection *connection = *it;
				if (connection)
				{
					int maxX = gCity_00B43CEC->CellCountX() - 1;
					int maxZ = gCity_00B43CEC->CellCountZ() - 1;
					connection->GetConnectionCell(x, z);
					if (x < 0)
						x = 0;
					if (z < 0)
						z = 0;
					if (x > maxX)
						x = maxX;
					if (z > maxZ)
						z = maxZ;
				}
				(*it)->SetIsActive(IsPowered(x, z));
			}
		}
		step = kStateIdle;
		SendUIMessage_006EE960(0xea418d8f, 8, 0, 0, 0, 0);
		break;
	}
	}
}
#pragma code_seg()
// @place 00411D70 ?clear@?$_List_base@V?$cRZAutoRefCount@VcISC4NeighborConnection@@@@V?$OccupantListAlloc_006EE960@V?$cRZAutoRefCount@VcISC4NeighborConnection@@@@@@@_STL@@QAEXXZ
// @place 00421660 ?clear@?$_List_base@V?$cRZAutoRefCount@VcISC4NeighborDeal@@@@V?$PowerListAlloc_006EE960@V?$cRZAutoRefCount@VcISC4NeighborDeal@@@@@@@_STL@@QAEXXZ
