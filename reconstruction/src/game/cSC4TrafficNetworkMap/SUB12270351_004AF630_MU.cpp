#include "cISC4City.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cISC4PathInfo.h"
#include "cISTETerrain.h"
#include "cSC4TrafficNetworkMap.h"

extern float DAT_00b217f0_004AF630;   // initial value of every component of the queried point
extern cISC4City *DAT_00b43cec_004AF630;

inline int FloorToInt_004AF630(float value)
{
	// adding 1.5 * 2^23 leaves the rounded integer in the low bits of the float
	float rounded = value - 0.5f + 12582912.0f;
	int result = *reinterpret_cast<int *>(&rounded) - 0x4b400000;
	int next = result + 1;
	if (value == (float)next)
		result = next;
	return result;
}

#pragma code_seg(".text$004AF630")
float cSC4TrafficNetworkMap::GetRoadAltitude(float x, float z) const
{
	float altitude = 0.0f;
	if (DAT_00b43cec_004AF630->LocationIsInBounds(x, z))
	{
		int cellX = FloorToInt_004AF630(x * 0.0625f);
		int cellZ = FloorToInt_004AF630(z * 0.0625f);
		cISC4NetworkOccupant *network = FindNetworkOccupant(cellX, cellZ, 0x1f4f, true);
		if (network)
		{
			if (network->HasAnyNetworkFlag(0x304))
			{
				cS3DVector3 point;
				point.x = DAT_00b217f0_004AF630;
				point.y = DAT_00b217f0_004AF630;
				point.z = DAT_00b217f0_004AF630;
				network->AsOccupant()->GetPosition(&point);
				point.x = x;
				point.z = z;
				cISC4PathInfo *surface = network->GetPathInfo();
				if (surface && surface->SnapPointToAnyPath(point, 0, 0) != -1)
					altitude = point.y;
				else
					altitude = DAT_00b43cec_004AF630->GetTerrain()->GetAltitude(x, z);
			}
			else
				altitude = network->GetAltitude(x, z);
		}
		else
			altitude = DAT_00b43cec_004AF630->GetTerrain()->GetAltitude(x, z);
	}
	return altitude;
}
#pragma code_seg()
