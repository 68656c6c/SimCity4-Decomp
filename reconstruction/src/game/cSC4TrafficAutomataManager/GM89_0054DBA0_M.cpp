#include "cSC4TrafficAutomataManager.h"
#include "cISC4City.h"
#include "cISC4TrafficSimulator.h"

extern cISC4City *DAT_00b43cec;

#pragma code_seg(".text$0054DBA0")
bool cSC4TrafficAutomataManager::Init()
{
	if (!isInitialized)
	{
		cSC4AutomataManager::Init();
		nextCellX = -1;
		nextCellZ = -1;
		if (DAT_00b43cec)
		{
			trafficSimulator = DAT_00b43cec->GetTrafficSimulator();
			trafficSimulator->AddRef();
		}
		effectManager.timer.Start();
	}
	return true;
}
#pragma code_seg()
