#include "cIGZMessageServer2.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cISC4Demolition.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4NeighborsSimulator.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISC4PowerPoleOccupant.h"
#include "cISC4SimGrid.h"
#include "cISC4Simulator.h"
#include "cISC4ZoneManager.h"
#include "cSC4PowerSimulator.h"
#include "SC4MessageIDs.h"

extern cISC4City *gCity_00B43CEC;
extern cIGZMessageServer2 *gMessageServer_00B43CCC;

// consumptionMap, for its erase() at 0x00465990
struct Rec84_006F0110;
struct Vec84_006F0110
{
	Rec84_006F0110 *begin, *end, *endOfStorage;
	Rec84_006F0110 *erase(Rec84_006F0110 *first, Rec84_006F0110 *last);
};

#pragma code_seg(".text$006F0110")
bool cSC4PowerSimulator::Shutdown()
{
	if (isInitialized)
	{
		isInitialized = false;
		if (city)
		{
			city->Release();
			city = 0;
		}
		if (occupantManager)
		{
			occupantManager->Release();
			occupantManager = 0;
		}
		if (demolition)
		{
			demolition->Release();
			demolition = 0;
		}
		if (zoneManager)
		{
			zoneManager->Release();
			zoneManager = 0;
		}
		if (departmentBudget)
		{
			departmentBudget->Release();
			departmentBudget = 0;
		}
		if (budgetSimulator)
		{
			budgetSimulator->Release();
			budgetSimulator = 0;
		}
		cIGZMessageServer2 *messageServer = gMessageServer_00B43CCC;
		if (messageServer)
		{
			messageServer->RemoveNotification(this, kSC4MessageInsertOccupant);
			messageServer->RemoveNotification(this, kSC4MessageRemoveOccupant);
			messageServer->RemoveNotification(this, kSC4MessageZoningChange);
			messageServer->RemoveNotification(this, kSC4MessageTypeIngredChangesMade);
			messageServer->RemoveNotification(this, kSC4MessageTerrainHeightsChanged);
			messageServer->RemoveNotification(this, kSC4MessageOrdinanceUpdated);
			messageServer->RemoveNotification(this, 0xe8bda2e7);
			messageServer->RemoveNotification(this, 0xea418d8f);
			messageServer->RemoveNotification(this, kSC4MessageConnectionsReady);
			messageServer->RemoveNotification(this, kSC4MessagePostCityInit);
		}
		cISC4Simulator *simulator = gCity_00B43CEC->GetSimulator();
		if (simulator)
			simulator->RemoveAgent(this);
	}
	if (isActive)
	{
		isActive = false;
		for (std::list<PowerPlantNode>::iterator it = powerPlants.begin(), end = powerPlants.end(); it != end; ++it)
			(*it).plant->Release();
		powerPlants.clear();
		for (std::vector<cISC4PowerPoleOccupant *>::iterator it = powerPoles.begin(), end = powerPoles.end(); it != end; ++it)
		{
			cISC4PowerPoleOccupant *pole = *it;
			pole->BreakAllConnectionsAtDestination(false);
			pole->Release();
		}
		powerPoles.clear();
		powerPoleCount = 0;
		distressedPoleCount = 0;
		if (wireBits)
		{
			delete[] wireBits;
			wireBits = 0;
		}
		if (currentGridBits)
		{
			delete[] currentGridBits;
			currentGridBits = 0;
		}
		if (poweredBits)
		{
			delete[] poweredBits;
			poweredBits = 0;
		}
		if (newPoweredBits)
		{
			delete[] newPoweredBits;
			newPoweredBits = 0;
		}
		if (poweredGrid)
		{
			poweredGrid->Shutdown();
			poweredGrid->Release();
			poweredGrid = 0;
		}
		if (neighborsSimulator)
		{
			neighborsSimulator->Release();
			neighborsSimulator = 0;
		}
		Vec84_006F0110 &rows = reinterpret_cast<Vec84_006F0110 &>(consumptionMap);
		rows.erase(rows.begin, rows.end);
	}
	return true;
}
#pragma code_seg()
