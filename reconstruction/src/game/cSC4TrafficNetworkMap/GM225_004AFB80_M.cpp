#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004AFB80")
void cSC4TrafficNetworkMap::TickSingleIntersection(cISC4NetworkOccupant *occupant, IntersectionArray &intersection, float elapsed)
{
	for (int i = 0; i < 4; i++)
	{
		IntersectionInfo &side = intersection.sides[i];
		switch (side.type)
		{
		case 2:
			side.timeLeft -= elapsed;
			if (side.timeLeft <= 0.0f)
			{
				side.isOpen = !side.isOpen;
				side.isChanging = false;
				intersection.needsPropUpdate = true;
				if (side.isOpen)
					side.timeLeft = side.openTime;
				else
					side.timeLeft = side.closedTime;
			}
			else if (side.timeLeft < 0.75f && !side.isChanging)
			{
				side.isChanging = true;
				intersection.needsPropUpdate = true;
			}
			break;
		}
	}
	if (intersection.needsPropUpdate)
		UpdateIntersectionProps(occupant, intersection, false);
}
#pragma code_seg()
