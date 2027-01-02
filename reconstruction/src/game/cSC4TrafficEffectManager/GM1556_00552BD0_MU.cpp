#include "cISC4AutomataControllerManager.h"
#include "cISC4City.h"
#include "cSC4TrafficEffectManager.h"
#include "cS3DVector3.h"

extern cISC4City *DAT_00b43cec;

#pragma code_seg(".text$00552BD0")
// Ends the effects whose time is over and moves the others with their occupants.
void cSC4TrafficEffectManager::Update()
{
	uint32_t now = timer.GetElapsedTime();
	if (now >= nextUpdate)
	{
		nextUpdate = now + 500;
		uint32_t elapsed = now - lastUpdate;
		std::list<cSC4TrafficEffect>::iterator it = effects.begin();
		while (it != effects.end())
		{
			std::list<cSC4TrafficEffect>::iterator current = it++;
			cSC4TrafficEffect &effect = *current;
			if (effect.timeLeft < elapsed)
			{
				if (effect.hasControllers && effect.occupant)
				{
					DAT_00b43cec->GetAutomataControllerManager()->RemoveControllers(effect.occupant);
					effect.hasControllers = false;
				}
				effect.occupant = 0;
				effect.timeLeft = 0;
				effects.erase(current);
			}
			else
			{
				effect.timeLeft -= elapsed;
				if (effect.occupant)
				{
					cS3DVector3 position;
					effect.occupant->GetPosition(&position);
					int32_t cellX, cellZ;
					DAT_00b43cec->PositionToCell(position.x, position.z, cellX, cellZ);
					if (effect.x != cellX || effect.z != cellZ)
					{
						effect.z = cellZ;
						effect.x = cellX;
						UpdateAreas(effect);
					}
				}
			}
		}
		lastUpdate = now;
	}
}
#pragma code_seg()
