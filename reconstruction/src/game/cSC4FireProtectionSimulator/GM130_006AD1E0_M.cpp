#include "cISC4DepartmentBudget.h"
#include "cISC4FlammabilitySimulator.h"
#include "cSC4FireProtectionSimulator.h"

#pragma code_seg(".text$006AD1E0")
bool cSC4FireProtectionSimulator::Shutdown()
{
	if (isInitialized)
	{
		isInitialized = false;
		if (firePlanes)
		{
			firePlanes->Shutdown();
			firePlanes.AsPPVoid();   // releases it
		}
		ProtectionShutdown();
		if (flammabilitySimulator)
		{
			flammabilitySimulator->Release();
			flammabilitySimulator = 0;
		}
		if (departmentBudget)
		{
			departmentBudget->Release();
			departmentBudget = 0;
		}
	}
	return true;
}
#pragma code_seg()
