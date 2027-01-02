#include "cSC4TrafficAutomataManager.h"
#include "cISC4TrafficSimulator.h"

#pragma code_seg(".text$00552D00")
bool cSC4TrafficAutomataManager::Shutdown()
{
	if (isInitialized)
	{
		if (trafficSimulator)
		{
			trafficSimulator->Release();
			trafficSimulator = 0;
		}
		for (std::vector<tResponseAutomataInfo>::iterator it = responseAutomata.begin(); it != responseAutomata.end(); it++)
		{
			if (it->occupant)
				it->occupant->Release();
		}
		responseAutomata.clear();
		effectManager.Shutdown();
	}
	return cSC4AutomataManager::Shutdown();
}
#pragma code_seg()
