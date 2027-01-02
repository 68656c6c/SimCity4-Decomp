#include "cIGZMessage2Standard.h"
#include "cSC4PollutionSimulator.h"
#include "SC4MessageIDs.h"

#pragma code_seg(".text$006E8E20")
bool cSC4PollutionSimulator::DoMessage(cIGZMessage2 *message)
{
	uint32_t type = message->GetType();
	switch (type)
	{
	case kSC4MessageSimNewDay:
		DoDailySimulation();
		break;
	case 0x66956810:   // kSC4MessageSimBegin or kSC4MessageSimOneShot
		SimulationBegin();
		break;
	case kSC4MessageSimNewMonth:
		DoMonthlySimulation();
		break;
	case kSC4MessageInsertOccupant:
	case kSC4MessageRemoveOccupant:
	{
		cISC4Occupant *occupant = static_cast<cISC4Occupant *>(static_cast<cIGZMessage2Standard *>(message)->GetVoid1());
		DoOccupantChanged(occupant, type == kSC4MessageInsertOccupant);
		break;
	}
	case kSC4MessagePreViewLevelChange:
	{
		bool show = *static_cast<int32_t *>(static_cast<cIGZMessage2Standard *>(message)->GetVoid2()) == 1;
		if (showEffects == show)
			break;
		showEffects = show;
	}
	// the effects follow the new state
	case kSC4MessagePostCityInit:
		UpdatePollutionVisualEffect();
		break;
	case kSC4MessageTypeIngredChangesMade:
		ReadSimulatorTunableValues();
		break;
	}
	return true;
}
#pragma code_seg()
