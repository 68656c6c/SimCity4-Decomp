#include <string.h>
#include <string>
#include <vector>
#include "cIGZMessageServer2.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cISC4Demolition.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4HistoryWarehouse.h"
#include "cISC4LineItem.h"
#include "cISC4NeighborsSimulator.h"
#include "cISC4OccupantManager.h"
#include "cISC4SimGrid.h"
#include "cISC4Simulator.h"
#include "cISC4ZoneManager.h"
#include "cSC4PowerSimulator.h"
#include "SC4MessageIDs.h"

extern bool gIsPowerSimulatorCreated_00B4A5AC;
extern cISC4City *gCity_00B43CEC;
extern cISC4Demolition *gDemolition_00B43D00;
extern cISC4Simulator *gSimulator_00B43D5C;
extern cISC4HistoryWarehouse *gHistoryWarehouse_00B43DC0;
extern cIGZMessageServer2 *gMessageServer_00B43CCC;
void *AllocateObject_006F03B0(size_t size);                         // 0x005E55E0

// The grid object (0x44 bytes). Its vtables are only known by address, so both vptrs are set by hand; the
// vtable of the second interface (0x00A80784, pure) is stored first, by that base's own constructor.
extern char VT_00a80784[], VT_00a878c0[], VT_00a878a4_006F03B0[];
struct cSimGridInterface_006F03B0 { void *vptr; };
struct cSimGridSerializable_006F03B0
{
	cSimGridSerializable_006F03B0() : vptr(VT_00a80784) {}
	void *vptr;
};
struct cSC4SimGrid_006F03B0 : cSimGridInterface_006F03B0, cSimGridSerializable_006F03B0
{
	cSC4SimGrid_006F03B0()
	{
		cSimGridInterface_006F03B0::vptr = VT_00a878c0;
		cSimGridSerializable_006F03B0::vptr = VT_00a878a4_006F03B0;
		field_0x08 = false;
		field_0x0c = 0;
		classID = 0x49b9e602;
		field_0x18 = 0;
		field_0x38 = 0;
		field_0x3c = 0;
		field_0x40 = 0;
	}
	static void *operator new(size_t size) { return AllocateObject_006F03B0(size); }

	bool field_0x08;
	int field_0x0c;
	uint32_t classID;
	int field_0x14;
	int field_0x18;
	char pad_0x1c[0x38 - 0x1c];
	int field_0x38, field_0x3c, field_0x40;
};

// a map of rows; the game's resize takes the new row by reference. Its body is visible (from the asm at
// 0x004623F0, not byte-verified): the original does not destroy the empty row after the call.
class cConsumptionMap_006F03B0 : public std::vector<std::vector<short> >
{
public:
	void resize(size_type count, const std::vector<short> &row)   // 0x004623F0
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), row);
	}
};

#pragma code_seg(".text$006F03B0")
// Takes its interfaces from the city, sets up the notifications and the consumption map, then the power grid and the budget line.
bool cSC4PowerSimulator::Init()
{
	if (!gIsPowerSimulatorCreated_00B4A5AC)
		gIsPowerSimulatorCreated_00B4A5AC = true;
	if (!city)
	{
		city = gCity_00B43CEC;
		city->AddRef();
	}
	if (!occupantManager)
	{
		occupantManager = city->GetOccupantManager();
		occupantManager->AddRef();
	}
	if (!zoneManager)
	{
		zoneManager = city->GetZoneManager();
		zoneManager->AddRef();
	}
	if (!demolition)
	{
		demolition = gDemolition_00B43D00;
		demolition->AddRef();
	}
	if (!neighborsSimulator)
	{
		neighborsSimulator = city->GetNeighborsSimulator();
		neighborsSimulator->AddRef();
	}
	if (!budgetSimulator)
	{
		budgetSimulator = city->GetBudgetSimulator();
		budgetSimulator->AddRef();
	}
	if (budgetSimulator && !departmentBudget)
	{
		departmentBudget = budgetSimulator->GetDepartmentBudget(0x8910bc8a);
		if (departmentBudget)
			departmentBudget->AddRef();
	}
	if (!isActive)
	{
		isActive = true;
		ReadSimulatorTunableValues();
		cISC4Simulator *simulator = gSimulator_00B43D5C;
		if (simulator)
		{
			cRZString name("cSC4PowerSimulator");
			simulator->AddAgent(this, 6, name, 2);
			simulator->AddAgent(this, 4, name, 2);
			simulator->AddAgent(this, 10, name, 2);
		}
		cISC4HistoryWarehouse *history = gHistoryWarehouse_00B43DC0;
		if (history)
		{
			history->SetHistoryDataQueueLength(0xaa120d5e, 2);
			history->SetHistoryDataQueueLength(0xaa120d61, 2);
			history->SetHistoryDataQueueLength(0xaa120d63, 2);
			history->SetHistoryDataQueueLength(0xaa120d65, 2);
			history->SetHistoryDataQueueLength(0xaa120d66, 2);
			history->SetHistoryDataQueueLength(0xaa120d68, 2);
			history->SetHistoryDataQueueLength(0xaa120d6a, 2);
			history->SetHistoryDataQueueLength(0xaa120d6b, 2);
			history->SetHistoryDataQueueLength(0xaa120d6d, 2);
		}
		cIGZMessageServer2 *messageServer = gMessageServer_00B43CCC;
		if (messageServer)
		{
			messageServer->AddNotification(this, kSC4MessageInsertOccupant);
			messageServer->AddNotification(this, kSC4MessageRemoveOccupant);
			messageServer->AddNotification(this, kSC4MessageZoningChange);
			messageServer->AddNotification(this, kSC4MessageTypeIngredChangesMade);
			messageServer->AddNotification(this, kSC4MessageTerrainHeightsChanged);
			messageServer->AddNotification(this, kSC4MessageOrdinanceUpdated);
			messageServer->AddNotification(this, 0xe8bda2e7);
			messageServer->AddNotification(this, 0xea418d8f);
			messageServer->AddNotification(this, kSC4MessageConnectionsReady);
			messageServer->AddNotification(this, kSC4MessagePostCityInit);
		}
		uint32_t width = city->CellCountX();
		uint32_t height = city->CellCountZ();
		if (consumptionMap.size() != width)
		{
			reinterpret_cast<cConsumptionMap_006F03B0 &>(consumptionMap).resize(width, std::vector<int16_t>());
			for (uint32_t x = 0; x < width; x++)
			{
				consumptionMap[x].resize(height, 0);
				for (uint32_t z = 0; z < height; z++)
					consumptionMap[x][z] = 0;
			}
		}
	}
	if (!isInitialized)
	{
		isInitialized = true;
		unknown_0x2d8 = false;
		isUpdateNeeded = false;
		isNewMonth = false;
		hasChangedCells = false;
		InitMarkAndWireBits();
		if (!poweredGrid)
		{
			poweredGrid = reinterpret_cast<cISC4SimGrid<uint8_t> *>(new cSC4SimGrid_006F03B0);
			poweredGrid->AddRef();
			poweredGrid->Init();
			poweredGrid->SetTractSize(1);
			poweredGrid->SetInstanceID(0x49d5bc86);
			poweredGrid->SetTractValues(0);
		}
		for (int type = 0; type < 10; type++)
		{
			for (int month = 0; month < 12; month++)
				monthlyConsumptionByPowerType[month][type] = 0;
			annualConsumption[type] = 0;
		}
		memset(&step, 0, sizeof(step));   // (the original stores the 0 and then the 4)
		step = 4;
		if (!departmentBudget)
		{
			departmentBudget = budgetSimulator->CreateDepartmentBudget(0x8910bc8a, 0x4a357eaf);
			departmentBudget->AddRef();
			departmentBudget->SetDepartmentName(0x6a3ff01c, 0x4a493980);
			departmentBudget->SetMaxAllowedFundingPercentage(maxFunding);
			departmentBudget->CreateLineItem(1, 0)->SetName(0x6a3ff01c, 0x2a75f757);
		}
	}
	return true;
}
#pragma code_seg()
