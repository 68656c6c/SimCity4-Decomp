#include "cISC4Occupant.h"
#include "cISC4PropOccupant.h"
#include "cSC4TrafficNetworkMap.h"

extern float DAT_00b217f0_004B0A00;

#pragma code_seg(".text$004B0A00")
void cSC4TrafficNetworkMap::SwitchStoplightStates(cISC4PropOccupant *stoplight)
{
	if (!stoplight)
		return;
	cS3DVector3 position(DAT_00b217f0_004B0A00, DAT_00b217f0_004B0A00, DAT_00b217f0_004B0A00);
	stoplight->AsOccupant()->GetPosition(&position);
	int x = (int)(position.x * 0.0625f);
	int z = (int)(position.z * 0.0625f);
	for (TileInfo *tile = SafeGetTileInfoAtCell(x, z); tile; tile = tile->next)
	{
		cISC4NetworkOccupant *occupant = tile->occupant;
		if (!occupant)
			continue;
		IntersectionMap::iterator it = intersections.find(occupant);
		if (it == intersections.end())
			continue;
		bool isChanged = false;
		IntersectionArray &intersection = (*it).second;
		IntersectionInfo *side = intersection.sides;
		for (int i = 0; i < 4; i++, side++)
		{
			if (side->type == 2)
			{
				side->isOpen = !side->isOpen;
				side->timeLeft = side->isOpen ? side->openTime : side->closedTime;
				isChanged = true;
			}
			else if (side->type == 3)
			{
				isChanged = true;
				side->isOpen = false;
				side->timeLeft = 5.0f;
			}
		}
		if (isChanged)
			UpdateIntersectionProps(tile->occupant, intersection, false);
	}
}
#pragma code_seg()
