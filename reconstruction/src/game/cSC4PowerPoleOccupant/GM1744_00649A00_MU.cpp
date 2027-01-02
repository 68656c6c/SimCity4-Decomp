#include "cSC4PowerPoleOccupant.h"

extern const float DAT_00b46760, DAT_00b4675c_00649A00;   // sCellWidthX and sCellWidthZ in the Mac builds

// The box of the cells this pole and the poles it has wires to stand in.
#pragma code_seg(".text$00649A00")
void cSC4PowerPoleOccupant::GetBoundingBox(cS3DVector3 *minCorner, cS3DVector3 *maxCorner)
{
	if (cellBoundsChanged)
	{
		const cS3DVector3 &ownPosition = position;
		minCellX = maxCellX = (int)(ownPosition.x / DAT_00b46760);
		minCellZ = maxCellZ = (int)(ownPosition.z / DAT_00b4675c_00649A00);
		for (std::vector<tConnection>::iterator connection = connections.begin(), last = connections.end(); connection != last; ++connection)
		{
			if (!connection->wires.empty())
			{
				if (minCellX > connection->cellX)
					minCellX = connection->cellX;
				else if (maxCellX < connection->cellX)
					maxCellX = connection->cellX;
				if (minCellZ > connection->cellZ)
					minCellZ = connection->cellZ;
				else if (maxCellZ < connection->cellZ)
					maxCellZ = connection->cellZ;
			}
		}
		cellBoundsChanged = false;
	}
	minCorner->x = (int)minCellX * DAT_00b46760;
	minCorner->z = (int)minCellZ * DAT_00b4675c_00649A00;
	minCorner->y = baseHeight;
	maxCorner->x = (int)(maxCellX + 1) * DAT_00b46760;
	maxCorner->z = (int)(maxCellZ + 1) * DAT_00b4675c_00649A00;
	maxCorner->y = position.y + 60.0f;
}
#pragma code_seg()
