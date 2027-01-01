#include "cSC4NetworkOccupant.h"

// The height of the network surface at (x, z), from the triangle of the corners that holds the point.

#pragma code_seg(".text$006197F0")
float cSC4NetworkOccupant::GetAltitude(float x, float z) const
{
	float dx = x - corners[0].x;
	float dz = z - corners[0].z;
	float altitude = corners[0].y;
	float opposite = corners[2].y;
	if (dx <= dz)
	{
		float corner = corners[1].y;
		float height = (opposite - corner) * dx + (corner - altitude) * dz;
		height *= 0.0625f;   // 1 / cell size
		height += altitude;
		return height;
	}
	float corner = corners[3].y;
	float height = (opposite - corner) * dz + (corner - altitude) * dx;
	height *= 0.0625f;   // 1 / cell size
	height += altitude;
	return height;
}
#pragma code_seg()
