#include <math.h>
#include "cISC4NetworkOccupant.h"
#include "cSC4TrafficNetworkMap.h"

extern float gUndefinedCoordinate_004AF260;                            // 0xB217F0
// a point that starts with the coordinates that mean "not set"
struct cUnsetVector3_004AF260 : cS3DVector3
{
	cUnsetVector3_004AF260() : cS3DVector3(gUndefinedCoordinate_004AF260) {}
	cUnsetVector3_004AF260 &operator=(const cS3DVector3 &other) { cS3DVector3::operator=(other); return *this; }
};
// a cell of the network, 16 units wide
// codegen-only: the position is passed around as one struct; two ints give other bytes
struct sNetworkCell_004AF260
{
	int x, z;
	sNetworkCell_004AF260(int cellX, int cellZ) : x(cellX), z(cellZ) {}
};
inline sNetworkCell_004AF260 GetNetworkCell_004AF260(float x, float z) { return sNetworkCell_004AF260((int)(x * 0.0625f), (int)(z * 0.0625f)); }
inline float Sign_004AF260(float value) { return value < 0.0f ? -1.0f : 1.0f; }
inline float Clamp_004AF260(float value, float low, float high) { return value < low ? low : (value > high ? high : value); }
// codegen-only: assigning the result of Clamp directly gives other bytes
inline void ClampTo_004AF260(float &value, float low, float high) { value = Clamp_004AF260(value, low, high); }
#pragma code_seg(".text$004AF260")
// Keeps a moving point on the network. If its new cell has no such network, the point is held at the inner side of each
// edge of its old cell that it crossed, and moved along that edge by the distance it went too far. The first such point in
// a cell with the network is taken, otherwise the point is clamped to its old cell; both put it at the road altitude.
// A point that hardly moved, or crossed no edge, goes to the nearest point of the network.
bool cSC4TrafficNetworkMap::ConstrainVectorToNetworkTile(const cS3DVector3 &from, cS3DVector3 &to, uint32_t networkFlags) const
{
	bool result = false;
	sNetworkCell_004AF260 cell = GetNetworkCell_004AF260(to.x, to.z);
	TileInfo *tile = SafeGetTileInfoAtCell(cell.x, cell.z);
	if (tile && tile->occupant && tile->occupant->HasAnyNetworkFlag(networkFlags))
		return true;
	cUnsetVector3_004AF260 delta;
	delta.x = to.x - from.x;
	delta.y = to.y - from.y;
	delta.z = to.z - from.z;
	if (delta.Length() > 1e-05f)
	{
		sNetworkCell_004AF260 fromCell = GetNetworkCell_004AF260(from.x, from.z);
		// bounds of the network cell that holds the start point
		cUnsetVector3_004AF260 low, high;
		low.x = (float)(fromCell.x * 16);
		low.z = (float)(fromCell.z * 16);
		high.x = (float)(fromCell.x * 16 + 16);
		high.z = (float)(fromCell.z * 16 + 16);
		cUnsetVector3_004AF260 crossings[2];
		int count = 0;
		float signX = Sign_004AF260(delta.x);
		float signZ = Sign_004AF260(delta.z);
		if (to.x < low.x)
		{
			crossings[count] = to;
			crossings[count].z += (low.x - to.x) * signZ;
			crossings[count++].x = low.x;
		}
		else if (to.x >= high.x)
		{
			crossings[count] = to;
			crossings[count].z += (to.x - high.x) * signZ;
			crossings[count++].x = high.x - 0.01f;
		}
		if (to.z < low.z)
		{
			crossings[count] = to;
			crossings[count].x += (low.z - to.z) * signX;
			crossings[count++].z = low.z;
		}
		else if (to.z >= high.z)
		{
			crossings[count] = to;
			crossings[count].x += (to.z - high.z) * signX;
			crossings[count++].z = high.z - 0.01f;
		}
		if (count == 0)
			return ConstrainPointToNetworkTile(to, networkFlags);
		for (int i = 0; i < count; ++i)
		{
			sNetworkCell_004AF260 crossedCell = GetNetworkCell_004AF260(crossings[i].x, crossings[i].z);
			TileInfo *crossed = SafeGetTileInfoAtCell(crossedCell.x, crossedCell.z);
			if (crossed && crossed->occupant && crossed->occupant->HasAnyNetworkFlag(networkFlags))
			{
				to = crossings[i];
				result = true;
				break;
			}
		}
		if (!result)
		{
			ClampTo_004AF260(to.x, low.x, high.x - 0.01f);
			ClampTo_004AF260(to.z, low.z, high.z - 0.01f);
		}
		to.y = GetRoadAltitude(to.x, to.z);
	}
	else
		result = ConstrainPointToNetworkTile(to, networkFlags);
	return result;
}
#pragma code_seg()
