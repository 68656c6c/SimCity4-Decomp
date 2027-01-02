#include "cISC4City.h"
#include "cSC4Watercraft.h"
#pragma intrinsic(sqrt,fabs)

class cSC4WatercraftManager
{
public:
	void DoneDocking(cISC4Lot *station, cSC4Watercraft *boat);   // 0x0056CFE0
};
extern cISC4City *DAT_00b43cec;
extern float DAT_00b22a80;   // fill value of an unset vector component

// A ferry that is far enough away from the station where it started gives its place there free.
#pragma code_seg(".text$0056D530")
void cSC4Watercraft::Ferry_ClearDockRequests()
{
	if (currentRoute.station && currentRoute.holdsDock) {
		cS3DVector3 center;
		center.x = DAT_00b22a80;
		center.y = DAT_00b22a80;
		center.z = DAT_00b22a80;
		currentRoute.station->GetCenter(&center.x);
		float dx = position.x - center.x, dy = position.y - center.y, dz = position.z - center.z;
		float distance = (float)fabs((float)sqrt(dx * dx + dy * dy + dz * dz));
		if (distance > dockRequestDistance) {
			cSC4WatercraftManager *manager = reinterpret_cast<cSC4WatercraftManager *>(DAT_00b43cec->GetWatercraftManager());
			isNearDock = false;
			if (manager) {
				manager->DoneDocking(currentRoute.station, this);
				currentRoute.holdsDock = false;
				SetAutomataFlag(0x10000000, false);
			}
		}
	}
}
#pragma code_seg()
