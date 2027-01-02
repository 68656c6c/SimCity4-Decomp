#include "cIGZMessage2Standard.h"
#include "cISC4City.h"
#include "cISC4VisualEffect.h"
#include "cS3DTransform.h"
#include "cSC4Watercraft.h"
#include "SC4MessageIDs.h"

class cSC4WatercraftManager
{
public:
	cSC4Watercraft *LookForBoatsAtPosition(cS3DVector3 place, cSC4Watercraft *except);   // 0x00568C10
};
extern cISC4City *gMgr833e_00569230;   // 0x00B43CEC

// GetBehavior() is declared with a pointer, but gives the number of the state.
#pragma code_seg(".text$00569230")
bool cSC4Watercraft::DoMessage(cIGZMessage2 *message)
{
	bool handled = false;
	uint32_t type = message->GetType();
	if (type != kSC4MessagePostCityInit) {   // that one reloads the parameters
		if (type == 0xac400a31 && isThrowingRope) {   // the rope has come down: a boat there is towed
			isThrowingRope = false;
			cISC4VisualEffect *effect = reinterpret_cast<cISC4VisualEffect *>(static_cast<cIGZMessage2Standard *>(message)->GetIGZUnknown());
			if (effect) {
				cS3DTransform transform;
				effect->GetSourceTransform(transform);
				if (transform.changeFlags & cS3DTransform::kTranslated) {
					cS3DVector3 place = transform.position;
					cSC4WatercraftManager *manager = reinterpret_cast<cSC4WatercraftManager *>(gMgr833e_00569230->GetWatercraftManager());
					if (manager) {
						cSC4Watercraft *boat = manager->LookForBoatsAtPosition(place, this);
						if (boat && boat != this && boat->AsOccupant()->IsOccupantGroup(0x4417) &&   // a boat that can be towed
							reinterpret_cast<int32_t>(boat->GetBehavior()) != kStateRunAground && reinterpret_cast<int32_t>(boat->GetBehavior()) != kStateSinking &&
							reinterpret_cast<int32_t>(boat->GetBehavior()) != kStateFadeOut && reinterpret_cast<int32_t>(boat->GetBehavior()) != kStateRemove) {
							towedBoat = boat;
							towedBoat->towingBoat = this;
							if (reinterpret_cast<int32_t>(towedBoat->GetBehavior()) == kStateDocking || reinterpret_cast<int32_t>(towedBoat->GetBehavior()) == kStateQueueing ||
								kStateWaiting == reinterpret_cast<int32_t>(towedBoat->GetBehavior()))
								towedBoat->PopState();
							towedBoat->PushState(kStateFollowing, 0, -1.0f, false, 0, 0, 0);
							towingBoat = 0;
						}
					}
				}
			}
		}
	}
	else {
		LoadDriveParameters();
		handled = true;
	}
	return cSC4Automaton::DoMessage(message) || handled;
}
#pragma code_seg()
