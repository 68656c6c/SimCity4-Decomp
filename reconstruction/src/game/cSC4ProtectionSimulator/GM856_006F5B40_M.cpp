#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"
#include "cS3DVector2.h"
#include "cSC4ProtectionSimulator.h"

extern cISC4LotManager *gLotManager_00B43D08;
float LengthOfLine2D(const cS3DVector2 &a, const cS3DVector2 &b);   // 0x005D76A0, in SC4GeometryUtilities on the Mac

#pragma code_seg(".text$006F5B40")
cISC4Occupant *cSC4ProtectionSimulator::DispatchFromNearestStation(float x, float z, uint32_t *callNumber)
{
	cS3DVector2 position;
	position.x = x;
	position.y = z;
	float nearestDistance = 3.4028235e+38f;
	cISC4Occupant *nearestStation = 0;
	for (SC4OccupantList::iterator it = stations.begin(); it != stations.end(); ++it)
	{
		cISC4Occupant *station = *it;
		uint32_t availabilityFlags = 0;
		GetDispatchesAtStation(station, &availabilityFlags, 0, 0);
		if (availabilityFlags)
		{
			cISC4Lot *lot = gLotManager_00B43D08->GetOccupantLot(station);
			if (lot == 0 || lot->HasRoadAccess())
			{
				cS3DVector3 stationPosition;
				station->GetPosition(&stationPosition);
				cS3DVector2 stationPosition2D;
				stationPosition2D.x = stationPosition.x;
				stationPosition2D.y = stationPosition.z;
				float distance = LengthOfLine2D(stationPosition2D, position);
				if (distance < nearestDistance)
				{
					nearestDistance = distance;
					nearestStation = station;
				}
			}
		}
	}
	*callNumber = 0;
	if (nearestStation)
		DispatchFromStation(nearestStation, callNumber);
	return nearestStation;
}
#pragma code_seg()
