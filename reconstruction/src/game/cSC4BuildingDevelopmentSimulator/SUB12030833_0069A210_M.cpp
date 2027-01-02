#include "cIGZCheatCodeManager.h"
#include "cIGZCommandServer.h"
#include "cIGZMessageServer2.h"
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
#include "cSC4BuildingDevelopmentSimulator.h"
#include "SC4MessageIDs.h"

extern cIGZCheatCodeManager *gCheatCodeManager;                // 0x00B43CAC
extern cIGZCommandServer *DAT_00b43cb0_007F4690;   // the command server
extern cISC4City *gCity;                                       // 0x00B43CEC

// mGrowthMarks: the tracts already tried, by developer type. Declared in parts here: the header node and the number of entries.
struct GrowthMarkNode_0069A210 { int color; GrowthMarkNode_0069A210 *parent; GrowthMarkNode_0069A210 *left; GrowthMarkNode_0069A210 *right; };
struct GrowthMarkTree_0069A210 { void Erase(GrowthMarkNode_0069A210 *node); };   // 0x006990B0
extern GrowthMarkNode_0069A210 *DAT_00b485e0;   // header
extern uint32_t DAT_00b485e4;                   // number of entries

#pragma code_seg(".text$0069A210")
bool cSC4BuildingDevelopmentSimulator::Shutdown()
{
	if (isInitialized)
	{
		isInitialized = false;
		cIGZCheatCodeManager *cheats = gCheatCodeManager;
		if (cheats)
		{
			cheats->RemoveNotification2(this, 0x491865e1);
			cheats->UnregisterCheatCode(0x491865e1);
			cheats->RemoveNotification2(this, 0x08dad89a);
			cheats->UnregisterCheatCode(0x08dad89a);
			cheats->RemoveNotification2(this, 0x6ab6a2d7);
			cheats->UnregisterCheatCode(0x6ab6a2d7);
		}
		cISC4Simulator *simulator = gCity->GetSimulator();
		if (simulator)
			simulator->RemoveAgent(this);
		if (messageServer)
		{
			messageServer->RemoveNotification(this, 0xe8bda2e7);
			messageServer->RemoveNotification(this, kSC4MessageTerrainHeightsChanged);
			messageServer->RemoveNotification(this, kSC4MessageInsertOccupant);
			messageServer->RemoveNotification(this, kSC4MessageRemoveOccupant);
			messageServer->RemoveNotification(this, 0x0b99ae81);
			DAT_00b43cb0_007F4690->UnregisterCommand(0x0b99ae81);
			messageServer->Release();
			messageServer = 0;
		}
		for (tDeveloperMap::iterator it = developers.begin(); it != developers.end(); ++it)
		{
			cISC4GrowthDeveloper *developer = it->second;
			developer->Shutdown();
			developer->Release();
		}
		developers.clear();
		for (tOccupantList::iterator it = specialBuildings.begin(); it != specialBuildings.end(); ++it)
			(*it)->Release();
		specialBuildings.clear();
		growthPlan.clear();
		declinePlan.clear();
		field_0x84.clear();
		field_0x90.clear();
		failedGrowth.clear();
		highestStages.clear();
		if (buildingMap) { buildingMap->Release(); buildingMap = 0; }
		if (constructionResources)
		{
			constructionResources->Shutdown();
			constructionResources->Release();
			constructionResources = 0;
		}
		if (tractDeveloper) { tractDeveloper->Release(); tractDeveloper = 0; }
		if (lotDeveloper) { lotDeveloper->Release(); lotDeveloper = 0; }
		if (landValueSimulator) { landValueSimulator->Release(); landValueSimulator = 0; }
		if (terrain) { terrain->Release(); terrain = 0; }
		if (powerSimulator) { powerSimulator->Release(); powerSimulator = 0; }
		if (zoneManager) { zoneManager->Release(); zoneManager = 0; }
		if (lotManager) { lotManager->Release(); lotManager = 0; }
		if (city) { city->Release(); city = 0; }
		if (resourceManager) { resourceManager->Release(); resourceManager = 0; }
		if (occupantManager) { occupantManager->Release(); occupantManager = 0; }
		if (DAT_00b485e4 != 0)
		{
			reinterpret_cast<GrowthMarkTree_0069A210 *>(&DAT_00b485e0)->Erase(DAT_00b485e0->parent);
			DAT_00b485e0->left = DAT_00b485e0;
			DAT_00b485e0->parent = 0;
			DAT_00b485e0->right = DAT_00b485e0;
			DAT_00b485e4 = 0;
		}
	}
	return true;
}
#pragma code_seg()
