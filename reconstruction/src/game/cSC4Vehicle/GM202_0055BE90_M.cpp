#include <math.h>
#include "cISC4City.h"
#include "cISTETerrain.h"
#include "cSC4Vehicle.h"

extern cISC4City *DAT_00b43cec;
extern cISTETerrain *DAT_00b43cf4;

#pragma code_seg(".text$0055BE90")
// A vehicle more than 5 m above or below the ground or the water falls when its piece of network is gone.
void cSC4Vehicle::HandleNetworkOccupantRemoved()
{
	if (!CheckAutomataFlag(1) && CheckAutomataFlag(2) && DAT_00b43cec->LocationIsInBounds(position.x, position.z))
	{
		float ground = DAT_00b43cf4->GetAltitude(position.x, position.z);
		float water = DAT_00b43cf4->GetWaterLevel(position.x, position.z);
		const float *surface = (ground < water) ? &water : &ground;
		if (5.0f < (float)fabs(position.y - *surface))
		{
			PushState(0xe, 0, -1.0f, false, 0, 0, 0);
			return;
		}
	}
	cSC4TrafficAutomaton::HandleNetworkOccupantRemoved();
}
#pragma code_seg()
