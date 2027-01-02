#include "cRZString.h"
#include "cSC4EmergencyVehicle.h"

#pragma code_seg(".text$00532290")
cRZString &cSC4EmergencyVehicle::GetDebugExtraText() const
{
	static cRZString text;
	text = cSC4Vehicle::GetDebugExtraText();
	switch (dispatchState)
	{
	case cISC4DispatchManager::kDispatchAtStation: text += " [at station]"; break;
	case cISC4DispatchManager::kDispatchRouteBlocked: text += " [route blocked]"; break;
	case cISC4DispatchManager::kDispatchDone: text += " [done]"; break;
	case cISC4DispatchManager::kDispatchEnRoute: text += " [en route]"; break;
	case cISC4DispatchManager::kDispatchNoResources: text += " [no resources]"; break;
	case cISC4DispatchManager::kDispatchHandlingEvent: text += " [handling event]"; break;
	case cISC4DispatchManager::kDispatchReturningHome: text += " [returning home]"; break;
	}
	if (CheckAutomataFlag(0x200))
	{
		cRZString attempts;
		attempts.Sprintf(" repath attempts: %d", repathAttempts);
		text += attempts;
	}
	return text;
}
#pragma code_seg()
