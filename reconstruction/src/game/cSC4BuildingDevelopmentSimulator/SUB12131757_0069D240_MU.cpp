#include "cIGZCheatCodeManager.h"
#include "cIGZCommandServer.h"
#include "cIGZMessageServer2.h"
#include "cIGZPersistResourceKeyList.h"
#include "cIGZPersistResourceManager.h"
#include "cISC4City.h"
#include "cISC4Demand.h"
#include "cISC4LandValueSimulator.h"
#include "cISC4LotDeveloper.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISC4PowerSimulator.h"
#include "cISC4Simulator.h"
#include "cISC4TractDeveloper.h"
#include "cISC4ZoneManager.h"
#include "cISTETerrain.h"
#include "cRZString.h"
#include "cSC4BuildingDevelopmentSimulator.h"
#include "SC4MessageIDs.h"

extern char VT_00a80784[], VT_00a878c0[], VT_00a878a4_0069D240[];
struct GridBase_0069D240 { void *classTable; };
struct GridSerializable_0069D240 { void *classTable; __forceinline GridSerializable_0069D240() { classTable = VT_00a80784; } };
struct ByteGrid_0069D240 : GridBase_0069D240, GridSerializable_0069D240   // the grid of uint8_t, class table 0x00A878C0
{
	bool field_0x08;
	int field_0x0c;
	uint32_t classID;
	int field_0x14;
	int field_0x18;
	char pad_0x1c[0x38 - 0x1c];
	int field_0x38, field_0x3c, field_0x40;
	__forceinline ByteGrid_0069D240()
	{
		GridBase_0069D240::classTable = VT_00a878c0;
		GridSerializable_0069D240::classTable = VT_00a878a4_0069D240;
		field_0x08 = false;
		field_0x0c = 0;
		classID = 0x49b9e602;
		field_0x18 = 0;
		field_0x38 = 0;
		field_0x3c = 0;
		field_0x40 = 0;
	}
};
struct cSC4Demand_0069D240 { cSC4Demand_0069D240(); char pad_0x00[0x54]; };   // cSC4Demand

extern cIGZPersistResourceManager *DAT_00b43ca8;               // the resource manager
extern cISC4City *gCity;                                       // 0x00B43CEC
extern cISC4ZoneManager *gZoneManager;                         // 0x00B43D14
extern cISC4LotManager *gLotManager;                           // 0x00B43D08
extern cISC4LandValueSimulator *gLandValueSimulator;           // 0x00B43D88
extern cISC4PowerSimulator *gPowerSimulator;                   // 0x00B43DA0
extern cISTETerrain *gTerrain;                                 // 0x00B43CF4
extern cISC4LotDeveloper *gB43d20_0069D240;               // 0x00B43D20
extern cISC4TractDeveloper *gB43d24_0069D240;             // 0x00B43D24
extern cIGZMessageServer2 *gMessageServer;                     // 0x00B43CCC
extern cIGZCommandServer *DAT_00b43cb0_007F4690;             // the command server
extern cISC4Simulator *gSimulator;                             // 0x00B43D5C
extern cIGZCheatCodeManager *gCheatCodeManager;                // 0x00B43CAC
extern const char *gName1_0069D240; extern const char *gName2_0069D240; extern const char *gName3_0069D240;   // the texts of three cheat codes, 0x00B0D1D0, 0x00B0D1D4, 0x00B0D1D8

#pragma code_seg(".text$0069D240")
bool cSC4BuildingDevelopmentSimulator::Init()
{
	if (!isInitialized)
	{
		isInitialized = true;
		StaticInit(this);
		cIGZPersistResourceManager *resources = DAT_00b43ca8;
		if (resources)
		{
			cIGZPersistResourceKeyList *exemplars = 0;
			if (resources->GetAvailableResourceListForType(&exemplars, 0x6534284a))
			{
				exemplars->EnumKeys(InitDynamicDataFromExemplar, this);
				exemplars->Release();
			}
		}
		ReadSimulatorTunableValues();
		if (!isLoaded)
		{
			for (tDeveloperMap::iterator it = developers.begin(); it != developers.end(); ++it)
				highestStages[it->first] = 0;
		}
		if (!resourceManager) { resourceManager = DAT_00b43ca8; resourceManager->AddRef(); }
		if (!city) { city = gCity; city->AddRef(); }
		if (!occupantManager) { occupantManager = city->GetOccupantManager(); occupantManager->AddRef(); }
		if (!zoneManager) { zoneManager = gZoneManager; zoneManager->AddRef(); }
		if (!lotManager) { lotManager = gLotManager; lotManager->AddRef(); }
		if (!landValueSimulator) { landValueSimulator = gLandValueSimulator; landValueSimulator->AddRef(); }
		if (!powerSimulator) { powerSimulator = gPowerSimulator; powerSimulator->AddRef(); }
		if (!terrain)
		{
			terrain = gTerrain;
			terrain->AddRef();
			vertexCountX = terrain->CellCountX() + 1;
			cellCountX = terrain->CellCountX();
			cellCountZ = terrain->CellCountZ();
		}
		if (!buildingMap)
		{
			buildingMap = reinterpret_cast<cISC4SimGrid<uint8_t> *>(new ByteGrid_0069D240);
			buildingMap->AddRef();
			buildingMap->Init();
			buildingMap->SetTractSize(1);
			buildingMap->SetInstanceID(0x49d5b678);
		}
		if (!constructionResources)
		{
			constructionResources = reinterpret_cast<cISC4Demand *>(new cSC4Demand_0069D240);
			constructionResources->AddRef();
			constructionResources->Init();
			constructionResources->SetSupplyValue(100.0f);
			constructionResources->SetDemandValue(0);
		}
		else
			constructionResources->Init();
		if (!lotDeveloper) { lotDeveloper = gB43d20_0069D240; lotDeveloper->AddRef(); }
		if (!tractDeveloper) { tractDeveloper = gB43d24_0069D240; tractDeveloper->AddRef(); }
		if (!messageServer)
		{
			messageServer = gMessageServer;
			messageServer->AddRef();
			messageServer->AddNotification(this, 0xe8bda2e7);
			messageServer->AddNotification(this, kSC4MessageTerrainHeightsChanged);
			messageServer->AddNotification(this, kSC4MessageInsertOccupant);
			messageServer->AddNotification(this, kSC4MessageRemoveOccupant);
			messageServer->AddNotification(this, 0x0b99ae81);
			DAT_00b43cb0_007F4690->RegisterCommand(0x0b99ae81, "PlaceBuilding", 0);
		}
		cISC4Simulator *simulator = gSimulator;
		cRZString name("cSC4BuildingDevelopmentSimulator");
		simulator->AddAgent(this, 0, name, 2);
		simulator->AddAgent(this, 4, name, 2);
		simulator->AddAgent(this, 6, name, 2);
		simulator->AddAgent(this, 10, name, 2);
		cIGZCheatCodeManager *cheats = gCheatCodeManager;
		if (cheats)
		{
			cheats->RegisterCheatCode(0x491865e1, cRZString(gName1_0069D240));
			cheats->AddNotification2(this, 0x491865e1);
			cheats->RegisterCheatCode(0x08dad89a, cRZString(gName2_0069D240));
			cheats->AddNotification2(this, 0x08dad89a);
			cheats->RegisterCheatCode(0x6ab6a2d7, cRZString(gName3_0069D240));
			cheats->AddNotification2(this, 0x6ab6a2d7);
		}
	}
	return true;
}
#pragma code_seg()
