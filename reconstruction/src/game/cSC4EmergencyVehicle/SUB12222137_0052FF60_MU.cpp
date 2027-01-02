#include "cISC4Occupant.h"
#include "cISndService.h"
#include "cSC4EmergencyVehicle.h"

extern cISndService *DAT_00b43cb8_0052FF60;

#pragma code_seg(".text$0052FF60")
void cSC4EmergencyVehicle::SetDispatchState(uint32_t value)
{
	if (dispatchState == value || FindState(0x10))
		return;
	dispatchState = value;
	SendCallbackMessage(7, GetDispatchState());
	cISndService *sounds = DAT_00b43cb8_0052FF60;
	switch (value)
	{
	case cISC4DispatchManager::kDispatchEnRoute:
	{
		SetState(kStateEnRoute, 0, -1.0f, false, 0, 0, 0);
		SetAutomataFlag(0x80, true);
		SetAutomataFlag(0x10000, true);
		SetAutomataFlag(0x800, true);
		SetAutomataFlag(0x1000, true);
		ShowEmergencyLights(true);
		uint32_t sound;
		if (IsOccupantGroup(0x4228))
			sound = 0x29de9021;
		else if (IsOccupantGroup(0x4202))
			sound = 0x9dc5728;
		else
			break;
		if (sounds)
			sounds->PostEvent(0xea451903, sound, reinterpret_cast<uint32_t>(this), 0, 0);
		return;
	}
	case cISC4DispatchManager::kDispatchReturningHome:
		SetState(0, 0, -1.0f, false, 0, 0, 0);
		SetAutomataFlag(0x80, false);
		SetAutomataFlag(0x10000, true);
		SetAutomataFlag(0x800, false);
		SetAutomataFlag(0x1000, false);
		ShowEmergencyLights(false);
		if (sounds)
			sounds->PostEvent(0x6a451908, reinterpret_cast<uint32_t>(this), 0, 0, 0);
		return;
	case cISC4DispatchManager::kDispatchRouteBlocked:
		if (sounds)
			sounds->PostEvent(0x6a451908, reinterpret_cast<uint32_t>(this), 0, 0, 0);
		SendPathBlockedMessage();
		return;
	case cISC4DispatchManager::kDispatchAtStation:
	case cISC4DispatchManager::kDispatchDone:
	case cISC4DispatchManager::kDispatchNoResources:
	case cISC4DispatchManager::kDispatchHandlingEvent:
		if (sounds)
			sounds->PostEvent(0x6a451908, reinterpret_cast<uint32_t>(this), 0, 0, 0);
		return;
	}
}
#pragma code_seg()
