#include "cISC4City.h"
#include "cISC4TrafficNetworkMap.h"
#include "cSC4EmergencyVehicle.h"

extern cISC4City *DAT_00b43cec_0052F870;
extern float DAT_00b22814_0052F870;   // fill value of an unset vector component

#pragma code_seg(".text$0052F870")
bool cSC4EmergencyVehicle::ValidateNetworkOccupant()
{
	if (!networkOccupant)
	{
		cS3DVector3 point(DAT_00b22814_0052F870, DAT_00b22814_0052F870, DAT_00b22814_0052F870);
		GetPosition(point);
		int32_t cellX, cellZ;
		DAT_00b43cec_0052F870->PositionToCell(point.x, point.z, cellX, cellZ);
		cISC4NetworkOccupant *occupant = DAT_00b43cec_0052F870->GetTrafficNetwork()->FindNetworkOccupant(cellX, cellZ);
		SetPath(occupant, 0, 0, false);
	}
	return networkOccupant != 0;
}
#pragma code_seg()
