#include "cISC4BudgetSimulator.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4FlammabilitySimulator.h"
#include "cISC4LineItem.h"
#include "cSC4FireProtectionSimulator.h"

extern cISC4FlammabilitySimulator *gFlammabilitySimulator_00B43D7C;

#pragma code_seg(".text$006AE240")
bool cSC4FireProtectionSimulator::Init()
{
	if (!isInitialized)
	{
		isInitialized = true;
		budgetPurpose = 0xea567bc3;
		ReadSimulatorTunableValues();
		ProtectionInit();
		if (!departmentBudget)
		{
			departmentBudget = budgetSimulator->CreateDepartmentBudget(0x28f55a9f, 0x4a357b40);
			departmentBudget->AddRef();
			departmentBudget->SetDepartmentName(0x6a3ff01c, 0xaa4935fe);
			departmentBudget->SetMaxAllowedFundingPercentage(maxFundingPercentage);
			departmentBudget->CreateLineItem(1, true);
			departmentBudget->GetLineItem(1)->SetDisplayFlag(1, false);
		}
		if (!flammabilitySimulator)
		{
			flammabilitySimulator = gFlammabilitySimulator_00B43D7C;
			flammabilitySimulator->AddRef();
		}
		if (protectionGrid)
			protectionGrid->SetInstanceID(0x49d5b8f9);
		if (unadjustedGrid)
			unadjustedGrid->SetInstanceID(0x89d5b91a);
		if (!firePlanes)
			firePlanes = new cSC4FirePlaneDispatchSource;
		if (firePlanes)
			firePlanes->Init();
	}
	return true;
}
#pragma code_seg()
