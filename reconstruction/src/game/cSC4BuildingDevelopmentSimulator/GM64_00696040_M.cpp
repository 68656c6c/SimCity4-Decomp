#include "cISC4City.h"
#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$00696040")
float cSC4BuildingDevelopmentSimulator::GetStagePopulationMultiplier() const
{
	return stagePopulationMultipliers[city->GetDifficultyLevel()];
}
#pragma code_seg()
