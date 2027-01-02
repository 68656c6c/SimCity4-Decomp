#include "cISC4AutomataControllerManager.h"
#include "cISC4City.h"
#include "cSC4TrafficEffectManager.h"

extern cISC4City *DAT_00b43cec;

#pragma code_seg(".text$0054ECC0")
bool cSC4TrafficEffectManager::ShutdownEffect(cSC4TrafficEffect &effect)
{
	if (effect.hasControllers && effect.occupant)
	{
		DAT_00b43cec->GetAutomataControllerManager()->RemoveControllers(effect.occupant);
		effect.hasControllers = false;
	}
	effect.occupant = 0;
	effect.timeLeft = 0;
	return true;
}
#pragma code_seg()
