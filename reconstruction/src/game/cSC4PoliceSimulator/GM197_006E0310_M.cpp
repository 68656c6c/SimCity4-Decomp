#include "cIGZMessageServer2.h"
#include "cISC4City.h"
#include "cISC4CrimeSimulator.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4OccupantManager.h"
#include "cSC4PoliceSimulator.h"

extern cISC4City *gCity_00B43CEC;

#pragma code_seg(".text$006E0310")
bool cSC4PoliceSimulator::Shutdown()
{
	if (isInitialized)
	{
		isInitialized = false;
		if (helicopters)
		{
			helicopters->Shutdown();
			helicopters.AsPPVoid();   // releases it
		}
		if (messageServer)
			messageServer->RemoveNotification(this, 0xa159d95);
		ProtectionShutdown();
		cISC4OccupantManager *occupantManager = gCity_00B43CEC->GetOccupantManager();
		occupantManager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(jails));
		occupantManager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(fundedJails));
		occupantManager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(jailbreaks));
		if (crimeSimulator)
		{
			crimeSimulator->Release();
			crimeSimulator = 0;
		}
		if (departmentBudget)
		{
			departmentBudget->Release();
			departmentBudget = 0;
		}
		if (jailDepartmentBudget)
		{
			jailDepartmentBudget->Release();
			jailDepartmentBudget = 0;
		}
	}
	return true;
}
#pragma code_seg()
