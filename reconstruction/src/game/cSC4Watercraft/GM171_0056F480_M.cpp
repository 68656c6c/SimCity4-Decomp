#include <math.h>
#include "cSC4Watercraft.h"
#pragma intrinsic(fabs)

#pragma code_seg(".text$0056F480")
FerryStationInformation cSC4Watercraft::Ferry_OtherStationInformation()
{
	if (fabs(currentRoute.position.x - stations[0].position.x) < 0.0001f && fabs(currentRoute.position.y - stations[0].position.y) < 0.0001f &&
		fabs(currentRoute.position.z - stations[0].position.z) < 0.0001f)
		return stations[1];
	return stations[0];
}
#pragma code_seg()
