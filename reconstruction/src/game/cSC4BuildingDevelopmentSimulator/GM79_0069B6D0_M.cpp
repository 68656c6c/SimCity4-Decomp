#include "cRZTimer.h"
#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$0069B6D0")
void cSC4BuildingDevelopmentSimulator::DoDailySimulation(int32_t)
{
	cRZTimer timer(4);
	timer.Start();
	if (usesGrowthPlan)
		ExecuteGrowthPlan();
	else
		Grow();
	ExecuteDeclinePlan();
}
#pragma code_seg()
