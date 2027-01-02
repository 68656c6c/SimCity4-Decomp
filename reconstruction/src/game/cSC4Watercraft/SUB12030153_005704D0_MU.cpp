#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cSC4Watercraft.h"
#pragma intrinsic(sqrt)

class cSC4WatercraftManager
{
public:
	bool RequestPermissionToDock(cISC4Lot *station, cSC4Watercraft *boat);   // 0x0056CEC0, name by its use: it fills the place that DoneDocking() clears
	bool RequestPermissionToQueue(cISC4Lot *station, cSC4Watercraft *boat);   // 0x0056CF50, name is ours
};
extern cISC4City *DAT_00b43cec_005704D0;
extern float DAT_00b22a80_005704D0;   // fill value of an unset vector component

__forceinline float Distance(const cS3DVector3 &a, const cS3DVector3 &b)
{
	cS3DVector3 difference;
	difference.x = a.x - b.x;
	difference.y = a.y - b.y;
	difference.z = a.z - b.z;
	return (float)sqrt(difference.x * difference.x + difference.y * difference.y + difference.z * difference.z);
}

// Near the station that it goes to, the ferry asks for a dock, then for a place in the queue.
// GetBehavior() is declared with a pointer, but gives the number of the state.
#pragma code_seg(".text$005704D0")
void cSC4Watercraft::Ferry_DockRequests()
{
	cISC4Lot *station = Ferry_OtherStationInformation().station;
	if (station) {
		cS3DVector3 center(DAT_00b22a80_005704D0, DAT_00b22a80_005704D0, DAT_00b22a80_005704D0);
		station->GetCenter(&center.x);
		if (Distance(position, center) < dockRequestDistance) {
			cSC4WatercraftManager *manager = reinterpret_cast<cSC4WatercraftManager *>(DAT_00b43cec_005704D0->GetWatercraftManager());
			if (manager) {
				if (reinterpret_cast<int32_t>(GetBehavior()) != kStateQueueing) {
					if (manager->RequestPermissionToDock(station, this))
						PushState(kStateDocking, 0, -1.0f, false, 0, 0, 0);
					else if (manager->RequestPermissionToQueue(station, this))
						PushState(kStateQueueing, 0, -1.0f, false, 0, 0, 0);
					else
						PushState(kStateFadeOut, 0, -1.0f, false, 0, 0, 0);
				}
				else if (manager->RequestPermissionToDock(station, this)) {
					PopState();
					PushState(kStateDocking, 0, -1.0f, false, 0, 0, 0);
				}
			}
		}
	}
}
#pragma code_seg()
