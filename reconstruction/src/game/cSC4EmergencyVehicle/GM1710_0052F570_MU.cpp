#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cSC4AutomataManager.h"
#include "cSC4EmergencyVehicle.h"

extern cISC4City *DAT_00b43cec_0052F570;
extern float DAT_00b21c84_0052F570;   // seconds to fade in or out
extern float DAT_00b22814_0052F570;   // fill value of an unset vector component
extern unsigned char DAT_00b21cb8_0052F570;   // distance in cells

// When it has faded out far enough, it fades in again and drives back to its source. It is removed when it has no source, is near it, or finds no way.
#pragma code_seg(".text$0052F570")
bool cSC4EmergencyVehicle::DoTeleportTick(float elapsed)
{
	if (opacity.GetCurrent() <= 0.6f && !GetMarkedForRemove())
	{
		SetOpacity(1.0f, DAT_00b21c84_0052F570);
		if (sourceOccupant)
		{
			cS3DVector3 source(DAT_00b22814_0052F570, DAT_00b22814_0052F570, DAT_00b22814_0052F570);
			sourceOccupant->GetPosition(&source);
			cS3DVector3 offset(DAT_00b22814_0052F570, DAT_00b22814_0052F570, DAT_00b22814_0052F570);
			GetPosition(offset);
			offset -= source;
			if (offset.Length() >= (float)(DAT_00b21cb8_0052F570 << 4))
			{
				SetDispatchState(cISC4DispatchManager::kDispatchReturningHome);
				cRZAutoRefCount<cISC4AutomataManager> manager(DAT_00b43cec_0052F570->GetVehicleManager());
				if (manager && manager->Dispatch(this, cISC4AutomataManager::tDispatchLocation(position),
					cISC4AutomataManager::tDispatchLocation(sourceOccupant), 2, 2))
				{
					repathAttempts = 0;
					SetState(0, 0, -1.0f, false, 0, 0, 0);
				}
				else
					Remove(false);
			}
			else
				Remove(false);
		}
		else
			Remove(false);
	}
	return true;
}
#pragma code_seg()
