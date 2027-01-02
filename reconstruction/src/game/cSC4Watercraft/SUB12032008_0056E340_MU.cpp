#include "cSC4Watercraft.h"

class cSC4OccupantGroupTemplate
{
public:
	// TODO(layout): only the field that is used here.
	struct PlayerDriveParams
	{
		char pad_0x00[0x08];
		float maxSpeed;   // +0x08
	};
	PlayerDriveParams *GetPlayerDriveParams();   // 0x0046B4A0
};

#pragma code_seg(".text$0056E340")
bool cSC4Watercraft::HandleEnterState(tAutomataState *state)
{
	bool result = cSC4Automaton::HandleEnterState(state);
	if (state) {
		switch (state->stateType) {
		case 0x10: {   // the player steers the boat
			tAutomataStatePlayerDrive *drive = static_cast<tAutomataStatePlayerDrive *>(state);
			EnableActiveSound(false);
			drive->field_0x30 = 0;
			drive->field_0x234 = maxRoll;
			cSC4OccupantGroupTemplate *group = reinterpret_cast<cSC4OccupantGroupTemplate *>(GetAutomataGroup());
			if (group) {
				cSC4OccupantGroupTemplate::PlayerDriveParams *parameters = group->GetPlayerDriveParams();
				if (parameters)
					drive->field_0x34 = parameters->maxSpeed;
				else
					drive->field_0x34 = 1.0f;
			}
			drive->field_0x128[7] = 15;
			drive->field_0x15c[7] = 0;
			drive->field_0x190[7] = 2000.0f;
			EndTowing();
			EndDocking();
			break;
		}
		case kStateRunAground:
		case kStateSinking:
			SetAutomataFlag(0x10000000, true);
			SetAutomataFlag(0x8000000, true);
			SendCallbackMessage(0xb, 0);
			crashTime = 0;
			EndTowing();
			EndDocking();
			break;
		case kStateRemove:
			SetAutomataFlag(0x10000000, true);
			SetAutomataFlag(0x8000000, true);
			Remove(true);
			EndTowing();
			EndDocking();
			break;
		case kStateFadeOut:
			SetAutomataFlag(0x10000000, true);
			SetAutomataFlag(0x8000000, true);
			Remove(false);
			EndTowing();
			EndDocking();
			break;
		case kStateDocking:
			SetAutomataFlag(0x10000000, true);
			isDocking = true;
			isNearDock = true;
			EndTowing();
			break;
		case kStateQueueing:
			SetAutomataFlag(0x10000000, true);
			isQueueing = true;
			speed = 0;
			steering = 0;
			EndTowing();
			break;
		case kStateWaiting:
			speed = 0;
			steering = 0;
			EndTowing();
			EndDocking();
			break;
		case kStateFollowing:
			wasTowed = true;
			SetAutomataFlag(0x10000000, true);
			EndDocking();
			break;
		}
	}
	return result;
}
#pragma code_seg()
