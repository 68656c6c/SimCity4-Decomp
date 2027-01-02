#include <string>
#include "cIGZMessageServer2.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4EffectsManager.h"
#include "cISC4HistoryWarehouse.h"
#include "cISC4LineItem.h"
#include "cISC4NeighborsSimulator.h"
#include "cISC4OrdinanceSimulator.h"
#include "cISC4PowerSimulator.h"
#include "cISC4PropDeveloper.h"
#include "cISC4ResidentialSimulator.h"
#include "cISC4SimGrid.h"
#include "cISC4Simulator.h"
#include "cISC4TrafficSimulator.h"
#include "cISC4ZoneManager.h"
#include "cRZString.h"
#include "cSC4PollutionSimulator.h"
#include "SC4MessageIDs.h"

extern cIGZMessageServer2 *gMessageServer_00B43CCC;
extern cISC4City *gCity_00B43CEC;
extern cISC4EffectsManager *gEffectsManager_00B43D1C;
extern cISC4LandfillDeveloper *gLandfillDeveloper_00B43D28;
extern cISC4Simulator *gSimulator_00B43D5C;
extern cISC4BudgetSimulator *gBudgetSimulator_00B43D64;
extern cISC4PropDeveloper *gPropDeveloper_00B43DB8;
extern cISC4HistoryWarehouse *gHistoryWarehouse_00B43DC0;
extern SC4Percentage gNoPercentage_00B49BC4;   // 0%, kSC4PercentageZero in the Mac build
extern SC4Percentage gMaxFunding_00B0D414;
void *GZNewArray_006E7130(unsigned n);
extern char VT_00a80784[], VT_00a879e0[], VT_00a879c4_006E7130[];

// The grid of int16_t (0x44 bytes). Its class tables are only known by address: both pointers are set by hand.
struct GridA_006E7130 { void *vt0; };
struct GridB_006E7130 { void *vt1; __forceinline GridB_006E7130() { vt1 = VT_00a80784; } };
struct PollGrid_006E7130 : GridA_006E7130, GridB_006E7130 {
	bool m8;
	int mC;
	unsigned m10;
	int m14;
	int m18;
	char pad_0x1c[0x38 - 0x1c];
	int m38, m3c, m40;
	__forceinline PollGrid_006E7130() {
		vt0 = VT_00a879e0;
		vt1 = VT_00a879c4_006E7130;
		m8 = false;
		mC = 0;
		m10 = 0x49b9e605;
		m18 = 0;
		m38 = 0;
		m3c = 0;
		m40 = 0;
	}
	void *operator new(unsigned n) { return GZNewArray_006E7130(n); }
};

#pragma code_seg(".text$006E7130")
bool cSC4PollutionSimulator::Init()
{
	StaticInit(this);
	if (!isLoaded)
	{
		for (int i = 0; i < 4; i++)
		{
			if (!sourceGrids[i])
			{
				sourceGrids[i] = reinterpret_cast<cISC4SimGrid<short> *>(new PollGrid_006E7130);
				sourceGrids[i]->AddRef();
				sourceGrids[i]->Init();
				sourceGrids[i]->SetTractSize(2);
				sourceGrids[i]->SetInstanceID(i + 0x89d5bbf0);
			}
			if (!pollutionGrids[i])
			{
				pollutionGrids[i] = reinterpret_cast<cISC4SimGrid<short> *>(new PollGrid_006E7130);
				pollutionGrids[i]->AddRef();
				pollutionGrids[i]->Init();
				if (i == 2)
					pollutionGrids[2]->SetTractSize(1);
				else
					pollutionGrids[i]->SetTractSize(2);
				pollutionGrids[i]->SetInstanceID(i + 0x49d5bc40);
			}
		}
		averageAir = 0;
		averageWater = 0;
		averageGarbage = 0;
		totalAir = 0;
		totalWater = 0;
		waterProduced = 0;
		lastWaterProduced = 0;
		waterTreated = 0;
		totalRadiation = 0;
		lastWaterTreated = 0;
		totalGarbageUncollected = 0;
		garbageAbducted = 0;
		garbageExportLimit = 0;
		garbageSupply = 0;
		garbageCapacity = 0;
		recyclingCenterEffect = gNoPercentage_00B49BC4;
		lastGarbageRecycled = 0.0;
		lastGarbageAbducted = 0;
		lastGarbageProduced = 0;
		lastGarbageImported = 0;
		lastGarbageExported = 0;
		lastGarbageIncinerated = 0;
		lastGarbageConvertedToEnergy = 0;
		lastGarbageLandfilled = 0;
		activeLandfillCells = 0;
		incineratorCapacity = 0;
		wasteToEnergyCapacity = 0;
		developedTracts = 0;
		recyclingCenterCount = recyclingCenters.size();
		tractsPerDay = (sourceGrids[0]->GetTractCountZ() * sourceGrids[0]->GetTractCountX()) / (mUpdatePeriod >> 1);
		tractIterator.SetUseStep(false);
		tractIterator.SetArea(SC4Rect<int32_t>(0, 0, sourceGrids[0]->GetTractCountX() - 1, sourceGrids[0]->GetTractCountZ() - 1));
		tractIterator.Reset(true);
		int32_t x, z;
		tractIterator.GetNext(&x, &z);
		currentCellX = x * 2;
		currentCellZ = z * 2;
		hasRadiationChanged = false;
		hasAirChanged = false;
		hasWaterChanged = false;
		hasGarbageChanged = false;
		gPropDeveloper_00B43DB8->AddPropRequester(this);
	}
	if (!isInitialized)
	{
		isInitialized = true;
		ReadSimulatorTunableValues();
		cISC4Simulator *simulator = gSimulator_00B43D5C;
		cRZString name("cSC4PollutionSimulator");
		simulator->AddAgent(this, 6, name, 2);
		simulator->AddAgent(this, 4, name, 2);
		if (!messageServer)
		{
			messageServer = gMessageServer_00B43CCC;
			messageServer->AddRef();
			messageServer->AddNotification(this, kSC4MessageInsertOccupant);
			messageServer->AddNotification(this, kSC4MessageRemoveOccupant);
			messageServer->AddNotification(this, kSC4MessagePostCityInit);
			messageServer->AddNotification(this, kSC4MessageTypeIngredChangesMade);
			messageServer->AddNotification(this, kSC4MessagePreViewLevelChange);
		}
		int tractsX = gCity_00B43CEC->CellCountX() / 8;
		int tractsZ = gCity_00B43CEC->CellCountZ() / 8;
		uint32_t count = tractsZ * tractsX;
		waterEffects.resize(count);
		airEffects.resize(count);
		radiationEffects.resize(count);
		garbageEffects.resize(count);
		for (uint32_t i = 0; i < count; i++)
		{
			waterEffects[i] = 0;
			airEffects[i] = 0;
			radiationEffects[i] = 0;
			garbageEffects[i] = 0;
		}
		effectTractIterator.SetUseStep(true);
		effectTractIterator.SetArea(SC4Rect<int32_t>(0, 0, tractsX - 1, tractsZ - 1));
		if (!departmentBudget)
		{
			departmentBudget = gBudgetSimulator_00B43D64->CreateDepartmentBudget(0x6a42a8f5, 0x4a357eaf);
			departmentBudget->SetDepartmentName(0x6a3ff01c, 0xca4938f8);
			departmentBudget->SetMaxAllowedFundingPercentage(gMaxFunding_00B0D414);
			departmentBudget->CreateLineItem(10, 0);
			departmentBudget->GetLineItem(10)->SetName(0x6a3ff01c, 0xca57fe96);
			departmentBudget->CreateLineItem(20, 0);
			departmentBudget->GetLineItem(20)->SetName(0x6a3ff01c, 0x4a57fff0);
			departmentBudget->CreateLineItem(30, 0);
			departmentBudget->GetLineItem(30)->SetName(0x6a3ff01c, 0x0a580005);
		}
		gHistoryWarehouse_00B43DC0->SetHistoryDataQueueLength(0xea110138, 2);
	}
	if (!city)
	{
		city = gCity_00B43CEC;
		city->AddRef();
	}
	if (!effectsManager)
	{
		effectsManager = gEffectsManager_00B43D1C;
		effectsManager->AddRef();
	}
	if (!ordinanceSimulator)
	{
		ordinanceSimulator = city->GetOrdinanceSimulator();
		ordinanceSimulator->AddRef();
	}
	if (!zoneManager)
	{
		zoneManager = city->GetZoneManager();
		zoneManager->AddRef();
	}
	if (!trafficSimulator)
	{
		trafficSimulator = city->GetTrafficSimulator();
		trafficSimulator->AddRef();
	}
	if (!residentialSimulator)
	{
		residentialSimulator = city->GetResidentialSimulator();
		residentialSimulator->AddRef();
	}
	if (!neighborsSimulator)
	{
		neighborsSimulator = city->GetNeighborsSimulator();
		neighborsSimulator->AddRef();
	}
	if (!powerSimulator)
	{
		powerSimulator = city->GetPowerSimulator();
		powerSimulator->AddRef();
	}
	landfillDeveloper = gLandfillDeveloper_00B43D28;
	return true;
}
#pragma code_seg()
