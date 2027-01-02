#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$00699EA0")
void cSC4BuildingDevelopmentSimulator::DoIdle(uint32_t)
{
	switch (updateState) {
	case 1:
		updatedDeveloper = developers.begin();
		updateState = 2;
	case 2:
		while (updatedDeveloper != developers.end()) {
			if (!(*updatedDeveloper).second->IsMapUpdateFinished())
				return;
			++updatedDeveloper;
		}
		updateState = 3;
	case 3:
		if (usesGrowthPlan)
			PlanGrowth();
		updateState = 4;
		return;
	case 4:
		PlanDecline();
		updateState = 0;
	}
}
#pragma code_seg()
