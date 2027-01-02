#include "cISC4NetworkOccupant.h"
#include "cSC4TrafficNetworkMap.h"
#pragma intrinsic(sqrt)

extern float gGInit_004AF000;
inline float GClamp_004AF000(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

#pragma code_seg(".text$004AF000")
// Moves the point to the nearest place of a cell with such a network, at most two cells away.
bool cSC4TrafficNetworkMap::ConstrainPointToNetworkTile(cS3DVector3 &position, uint32_t networkFlags) const
{
	cS3DVector3 nearest(gGInit_004AF000, gGInit_004AF000, gGInit_004AF000);
	float smallestDistance = 3.4028235e38f;
	TileInfo *found = 0;
	int cellX = (int)(position.x * 0.0625f);
	int cellZ = (int)(position.z * 0.0625f);
	TileInfo *own = SafeGetTileInfoAtCell(cellX, cellZ);
	if (own && own->occupant && own->occupant->HasAnyNetworkFlag(networkFlags))
		return true;
	struct { int x, z; } cell;
	for (cell.z = cellZ - 2; cell.z <= cellZ + 2; cell.z++)
	{
		for (cell.x = cellX - 2; cell.x <= cellX + 2; cell.x++)
		{
			TileInfo *tile = SafeGetTileInfoAtCell(cell.x, cell.z);
			if (tile && tile->occupant && tile->occupant->HasAnyNetworkFlag(networkFlags))
			{
				cS3DVector3 point;
				point.x = GClamp_004AF000(position.x, (float)(cell.x * 16), (float)(cell.x * 16 + 16));
				point.y = position.y;
				point.z = GClamp_004AF000(position.z, (float)(cell.z * 16), (float)(cell.z * 16 + 16));
				float dx = position.x - point.x;
				float dy = position.y - point.y;
				float dz = position.z - point.z;
				float distance = (float)sqrt(dz * dz + dy * dy + dx * dx);
				if (distance < smallestDistance)
				{
					smallestDistance = distance;
					nearest = point;
					found = tile;
				}
			}
		}
	}
	if (found)
	{
		position = nearest;
		position[1] = GetRoadAltitude(position[0], position[2]);
	}
	return found != 0;
}
#pragma code_seg()
