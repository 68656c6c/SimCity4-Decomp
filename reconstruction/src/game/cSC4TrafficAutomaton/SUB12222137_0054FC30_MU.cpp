#include <list>
#include <algorithm>
#include <float.h>
#include <math.h>
#include "cSC4TrafficAutomaton.h"
typedef std::list<cSC4TrafficAutomaton *> AutomatonList_0054FC30;
extern cISC4TrafficNetworkMap *DAT_00b43d54_0054FC30;
extern float DAT_00b2293c_0054FC30;
#pragma code_seg(".text$0054FC30")
cSC4TrafficAutomaton *cSC4TrafficAutomaton::FindLeaderInTile(cISC4NetworkOccupant *occupant, uint32_t key, uint32_t exitMask, uint32_t entryMask)
{
	cSC4TrafficAutomaton *nearest = 0;
	cISC4TrafficNetworkMap::TileInfo *tile = DAT_00b43d54_0054FC30->GetTileInfoByNetwork(occupant);
	if (tile)
	{
		float bestDistance = FLT_MAX;
		cS3DVector3 ownPosition = GetPathPos();
		AutomatonList_0054FC30 &automata = tile->automata;
		AutomatonList_0054FC30::iterator it;
		if (occupant == networkOccupant)
			it = std::find(automata.begin(), automata.end(), this);
		else
			it = automata.begin();
		for (; it != automata.end(); ++it)
		{
			cSC4TrafficAutomaton *other = *it;
			if (!other->GetMarkedForRemove() && ShouldCollide(other))
			{
				if (other->CheckAutomataFlag(0x2000)
					|| (other->GetPathKey() & exitMask) == (key & exitMask)
					|| (other->GetPathKey() & entryMask) == (key & entryMask))
				{
					cS3DVector3 otherPosition(DAT_00b2293c_0054FC30, DAT_00b2293c_0054FC30, DAT_00b2293c_0054FC30);
					other->GetPosition(otherPosition);
					otherPosition.y = ownPosition.y;
					float dx = otherPosition.x - ownPosition.x;
					float dy = otherPosition.y - ownPosition.y;
					float dz = otherPosition.z - ownPosition.z;
					float distance = sqrtf(dz * dz + dy * dy + dx * dx);
					if (distance < bestDistance)
					{
						bestDistance = distance;
						nearest = other;
					}
				}
			}
		}
	}
	return nearest;
}
#pragma code_seg()
