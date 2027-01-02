#include "cISC4AutomataControllerManager.h"
#include "cISC4City.h"
#include "cSC4TrafficEffectManager.h"

namespace std
{
template <> void _List_base<cSC4TrafficEffect, allocator<cSC4TrafficEffect> >::clear();   // 0x00551FC0, called here
}

extern cISC4City *DAT_00b43cec;

#pragma code_seg(".text$00552A20")
void cSC4TrafficEffectManager::Shutdown()
{
	for (std::list<cSC4TrafficEffect>::iterator it = effects.begin(); it != effects.end(); ++it)
	{
		if (it->hasControllers && it->occupant)
		{
			DAT_00b43cec->GetAutomataControllerManager()->RemoveControllers(it->occupant);
			it->hasControllers = false;
		}
		it->occupant = 0;
		it->timeLeft = 0;
	}
	effects.clear();
}
#pragma code_seg()
