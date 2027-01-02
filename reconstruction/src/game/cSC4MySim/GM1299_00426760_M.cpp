#include "cISC4AutomataManager.h"
#include "cISC4City.h"
#include "cSC4Automaton.h"
#include "cSC4MySim.h"

extern cISC4City *gCity;   // 0x00B43CEC

#pragma code_seg(".text$00426760")
// Makes a pedestrian under the ground to see which model it gets.
cGZPersistResourceKey cSC4MySim::GetRandomWalkModelKey()
{
	cGZPersistResourceKey key;
	cISC4AutomataManager *manager = gCity->GetPedestrianManager();
	if (manager)
	{
		cS3DVector3 position;
		position.x = 0;
		position.y = -100.0f;
		position.z = 0;
		cSC4Automaton *pedestrian = (cSC4Automaton *)manager->CreateAutomaton(0x4149, position, 2, key, 0, 0xff, 0);
		if (pedestrian)
		{
			pedestrian->AddRef();
			key = pedestrian->GetModelResourceKey(0);
			pedestrian->Remove(true);
			pedestrian->Release();
		}
	}
	return key;
}
