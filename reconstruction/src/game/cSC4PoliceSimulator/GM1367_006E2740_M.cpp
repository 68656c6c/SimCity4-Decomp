#include "cIGZMessageServer2.h"
#include "cISC4App.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4CrimeSimulator.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4LineItem.h"
#include "cSC4PoliceSimulator.h"

extern cISC4App *gApp_00B43C94;
extern cISC4CrimeSimulator *gCrimeSimulator_00B43D70;
extern bool gIsShutdownRegistered_00B49B60;

#pragma code_seg(".text$006E2740")
bool cSC4PoliceSimulator::Init()
{
	if (!isInitialized)
	{
		isInitialized = true;
		if (!gIsShutdownRegistered_00B49B60)
		{
			gIsShutdownRegistered_00B49B60 = true;
			gApp_00B43C94->RegisterShutdownCallbackFunction(StaticShutdown, 0);
		}
		ReadSimulatorTunableValues();
		ProtectionInit();
		budgetPurpose = 0xa567baa;
		if (!departmentBudget)
		{
			departmentBudget = budgetSimulator->CreateDepartmentBudget(0xa2963983, 0x4a357b40);
			departmentBudget->AddRef();
			departmentBudget->SetDepartmentName(0x6a3ff01c, 0xaa493855);
			departmentBudget->SetMaxAllowedFundingPercentage(maxFundingPercentage);
			departmentBudget->CreateLineItem(1, true)->SetDisplayFlag(1, false);
		}
		if (!jailDepartmentBudget)
		{
			jailDepartmentBudget = budgetSimulator->CreateDepartmentBudget(0xa2963984, 0x4a357b40);
			jailDepartmentBudget->AddRef();
			jailDepartmentBudget->SetDepartmentName(0x6a3ff01c, 0x4a4fc955);
			jailDepartmentBudget->SetMaxAllowedFundingPercentage(maxFundingPercentage);
			jailDepartmentBudget->CreateLineItem(1, true)->SetDisplayFlag(1, false);
		}
		if (!crimeSimulator)
		{
			crimeSimulator = gCrimeSimulator_00B43D70;
			crimeSimulator->AddRef();
		}
		if (messageServer)
			messageServer->AddNotification(this, 0xa159d95);
		if (protectionGrid)
			protectionGrid->SetInstanceID(0x49d5bbb9);
		if (unadjustedGrid)
			unadjustedGrid->SetInstanceID(0x49d5bbce);
		if (!helicopters)
			helicopters = new cSC4PoliceHelicopterDispatchSource;
		if (helicopters)
			helicopters->Init();
	}
	return true;
}
#pragma code_seg()
