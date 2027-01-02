#include <algorithm>
#include "cISC4Occupant.h"
#include "cSC4ProtectionSimulator.h"

#pragma code_seg(".text$006F6250")
void cSC4ProtectionSimulator::DoOccupantChanged(cISC4Occupant *occupant)
{
	if (occupant->GetType() == 0x278128a0)
	{
		SC4OccupantList::iterator it = std::find(stations.begin(), stations.end(), occupant);
		if (it != stations.end())
		{
			ProtectionEffect effect;
			ProtectionGetStationEffect(occupant, &effect);
			UpdateBothGridsByPosition(effect.x, effect.z, effect.radius);
		}
	}
}
#pragma code_seg()
