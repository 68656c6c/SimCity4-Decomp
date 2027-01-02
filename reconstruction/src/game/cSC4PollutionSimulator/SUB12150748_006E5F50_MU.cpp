#include "cIGZMessageServer2.h"
#include "cISC4City.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4EffectsManager.h"
#include "cISC4NeighborsSimulator.h"
#include "cISC4OccupantManager.h"
#include "cISC4OrdinanceSimulator.h"
#include "cISC4PowerSimulator.h"
#include "cISC4PropDeveloper.h"
#include "cISC4ResidentialSimulator.h"
#include "cISC4SimGrid.h"
#include "cISC4Simulator.h"
#include "cISC4TrafficSimulator.h"
#include "cISC4VisualEffect.h"
#include "cISC4ZoneManager.h"
#include "cSC4PollutionSimulator.h"
#include "SC4MessageIDs.h"

extern cISC4City *gCity_00B43CEC;

__forceinline void ReleaseEffect(std::vector<cISC4VisualEffect *> &effects, unsigned int i)
{
	if (effects[i])
	{
		if (effects[i]->IsStarted())
			effects[i]->Stop(1);
		effects[i]->Release();
		effects[i] = 0;
	}
}

#pragma code_seg(".text$006E5F50")
bool cSC4PollutionSimulator::Shutdown()
{
	if (isInitialized)
	{
		isInitialized = false;
		landfillDeveloper = 0;
		if (ordinanceSimulator)
		{
			ordinanceSimulator->Release();
			ordinanceSimulator = 0;
		}
		if (zoneManager)
		{
			zoneManager->Release();
			zoneManager = 0;
		}
		if (trafficSimulator)
		{
			trafficSimulator->Release();
			trafficSimulator = 0;
		}
		if (residentialSimulator)
		{
			residentialSimulator->Release();
			residentialSimulator = 0;
		}
		if (neighborsSimulator)
		{
			neighborsSimulator->Release();
			neighborsSimulator = 0;
		}
		if (powerSimulator)
		{
			powerSimulator->Release();
			powerSimulator = 0;
		}
		if (departmentBudget)
			departmentBudget = 0;

		cISC4OccupantManager *occupantManager = gCity_00B43CEC->GetOccupantManager();
		occupantManager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(waterTreatmentPlants));
		occupantManager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(incinerators));
		occupantManager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(wasteToEnergyBuildings));
		occupantManager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(recyclingCenters));
		recyclingCenterCount = recyclingCenters.size();

		int tractsX = gCity_00B43CEC->CellCountX() / 8;
		int tractsZ = gCity_00B43CEC->CellCountZ() / 8;
		unsigned int count = tractsX * tractsZ;
		for (unsigned int i = 0; i < count; i++)
		{
			ReleaseEffect(waterEffects, i);
			ReleaseEffect(airEffects, i);
			ReleaseEffect(radiationEffects, i);
			ReleaseEffect(garbageEffects, i);
		}
		waterEffects.resize(0);
		airEffects.resize(0);
		radiationEffects.resize(0);
		garbageEffects.resize(0);

		if (effectsManager)
		{
			effectsManager->Release();
			effectsManager = 0;
		}
		if (city)
		{
			city->Release();
			city = 0;
		}

		for (int g = 0; g < 4; g++)
		{
			if (sourceGrids[g])
			{
				sourceGrids[g]->Shutdown();
				sourceGrids[g]->Release();
				sourceGrids[g] = 0;
			}
			if (pollutionGrids[g])
			{
				pollutionGrids[g]->Shutdown();
				pollutionGrids[g]->Release();
				pollutionGrids[g] = 0;
			}
		}

		if (messageServer)
		{
			messageServer->RemoveNotification(this, kSC4MessageInsertOccupant);
			messageServer->RemoveNotification(this, kSC4MessageRemoveOccupant);
			messageServer->RemoveNotification(this, kSC4MessagePostCityInit);
			messageServer->RemoveNotification(this, kSC4MessageTypeIngredChangesMade);
			messageServer->RemoveNotification(this, kSC4MessagePreViewLevelChange);
			messageServer->Release();
			messageServer = 0;
		}

		cISC4Simulator *simulator = gCity_00B43CEC->GetSimulator();
		if (simulator)
			simulator->RemoveAgent(this);
		cISC4PropDeveloper *propDeveloper = gCity_00B43CEC->GetPropDeveloper();
		if (propDeveloper)
			propDeveloper->RemovePropRequester(this);
	}
	return true;
}
#pragma code_seg()
