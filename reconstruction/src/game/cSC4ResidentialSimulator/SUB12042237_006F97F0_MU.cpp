#include "cIGZMessageServer2.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4City.h"
#include "cISC4Demand.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4GrowthDeveloper.h"
#include "cISC4OccupantManager.h"
#include "cISC4Simulator.h"
#include "cSC4ResidentialSimulator.h"
#include "SC4MessageIDs.h"

extern cISC4City *g_b43cec_006F97F0;

#pragma code_seg(".text$006F97F0")
bool cSC4ResidentialSimulator::Shutdown()
{
	if (isInitialized)
	{
		isInitialized = false;
		cISC4Simulator *simulator = g_b43cec_006F97F0->GetSimulator();
		if (simulator)
			simulator->RemoveAgent(this);
		if (messageServer)
		{
			messageServer->RemoveNotification(this, kSC4MessageInsertOccupant);
			messageServer->RemoveNotification(this, kSC4MessageRemoveOccupant);
			messageServer->Release();
			messageServer = 0;
		}
		if (budgetSimulator)
		{
			budgetSimulator->Release();
			budgetSimulator = 0;
		}
		if (health.budgets[0])
		{
			health.budgets[0]->Release();
			health.budgets[0] = 0;
		}
		if (health.budgets[1])
		{
			health.budgets[1]->Release();
			health.budgets[1] = 0;
		}
		if (education.budgets[0])
		{
			education.budgets[0]->Release();
			education.budgets[0] = 0;
		}
		if (education.budgets[1])
		{
			education.budgets[1]->Release();
			education.budgets[1] = 0;
		}
		if (proximityMaps[2])
		{
			proximityMaps[2]->Shutdown();
			proximityMaps[2]->Release();
			proximityMaps[2] = 0;
		}
		if (proximityMaps[1])
		{
			proximityMaps[1]->Shutdown();
			proximityMaps[1]->Release();
			proximityMaps[1] = 0;
		}
		if (proximityMaps[0])
		{
			proximityMaps[0]->Shutdown();
			proximityMaps[0]->Release();
			proximityMaps[0] = 0;
		}
		int i;
		if (populationGrids[0])
		{
			for (i = 0; i < 3; i++)
			{
				populationGrids[i]->Shutdown();
				populationGrids[i]->Release();
				populationGrids[i] = 0;
			}
		}
		if (averageAgeMap)
		{
			averageAgeMap->Shutdown();
			averageAgeMap->Release();
			averageAgeMap = 0;
		}
		unsigned j;
		for (j = 0; j < schoolCoverage.size(); j++)
		{
			if (schoolCoverage[j])
			{
				schoolCoverage[j]->Shutdown();
				schoolCoverage[j]->Release();
				schoolCoverage[j] = 0;
			}
		}
		for (j = 0; j < hospitalCoverage.size(); j++)
		{
			if (hospitalCoverage[j])
			{
				hospitalCoverage[j]->Shutdown();
				hospitalCoverage[j]->Release();
				hospitalCoverage[j] = 0;
			}
		}
		if (schoolGrades)
		{
			schoolGrades->Shutdown();
			schoolGrades->Release();
			schoolGrades = 0;
		}
		if (hospitalGrades)
		{
			hospitalGrades->Shutdown();
			hospitalGrades->Release();
			hospitalGrades = 0;
		}
		if (eqGrids[0])
		{
			for (i = 0; i < 3; i++)
			{
				eqGrids[i]->Shutdown();
				eqGrids[i]->Release();
				eqGrids[i] = 0;
			}
		}
		if (hqGrids[0])
		{
			for (i = 0; i < 3; i++)
			{
				hqGrids[i]->Shutdown();
				hqGrids[i]->Release();
				hqGrids[i] = 0;
			}
		}
		if (demand)
		{
			demand->Release();
			demand = 0;
		}
		if (workGrid)
		{
			workGrid->Release();
			workGrid = 0;
		}
		if (city)
		{
			city->Release();
			city = 0;
		}
		if (buildingDevelopmentSimulator)
		{
			buildingDevelopmentSimulator->Release();
			buildingDevelopmentSimulator = 0;
		}
		if (occupantManager)
		{
			occupantManager->Release();
			occupantManager = 0;
		}
		if (developers[0])
		{
			developers[0]->Release();
			developers[0] = 0;
		}
		if (developers[1])
		{
			developers[1]->Release();
			developers[1] = 0;
		}
		if (developers[2])
		{
			developers[2]->Release();
			developers[2] = 0;
		}
		cISC4OccupantManager *manager = g_b43cec_006F97F0->GetOccupantManager();
		for (j = 0; j < schools.size(); j++)
		{
			manager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(schools[j]));
			schools[j].clear();
		}
		manager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(newSchools));
		newSchools.clear();
		for (j = 0; j < hospitals.size(); j++)
		{
			manager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(hospitals[j]));
			hospitals[j].clear();
		}
		manager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(newHospitals));
		newHospitals.clear();
		manager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(newOtherBuildings));
		newOtherBuildings.clear();
		manager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(otherBuildings));
		otherBuildings.clear();
	}
	return true;
}
#pragma code_seg()
