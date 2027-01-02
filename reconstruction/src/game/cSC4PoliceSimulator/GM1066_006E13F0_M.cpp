#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cS3DVector2.h"
#include "cS3DVector3.h"
#include "cSC4PoliceSimulator.h"

extern cISC4City *gCity_00B43CEC;

float LengthOfLine2D(const cS3DVector2 &a, const cS3DVector2 &b);   // 0x005D76A0, in SC4GeometryUtilities on the Mac

#pragma code_seg(".text$006E13F0")
cISC4Occupant *cSC4PoliceSimulator::GetNearestStation(int cellX, int cellZ)
{
	float nearestDistance = 3.4028235e+38f;
	cISC4Occupant *nearestStation = 0;
	cS3DVector2 position;
	gCity_00B43CEC->CellCenterToPosition(cellX, cellZ, position.x, position.y);
	for (SC4OccupantList::iterator it = stations.begin(); it != stations.end(); ++it)
	{
		cISC4Occupant *station = *it;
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
	return nearestStation;
}
#pragma code_seg()
