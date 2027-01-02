#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISC4PropOccupant.h"
#include "cISCPropertyHolder.h"
#include "cSC4TrafficNetworkMap.h"

extern cISC4City *DAT_00b43cec;

#pragma code_seg(".text$004AE850")
// Sets the states of the traffic lights and of the crossing gates to the signals of the four sides.
void cSC4TrafficNetworkMap::UpdateIntersectionProps(cISC4NetworkOccupant *occupant, IntersectionArray &intersection, bool immediately)
{
	bool isTrainComing = false;
	for (uint8_t i = 0; i < 4; i++)
	{
		if (intersection.sides[i].type == 3 && !intersection.sides[i].isOpen)
		{
			isTrainComing = true;
			break;
		}
	}
	DAT_00b43cec->GetOccupantManager();
	for (std::vector<cISC4PropOccupant *>::iterator it = intersection.props.begin(); it != intersection.props.end(); ++it)
	{
		cISC4PropOccupant *prop = *it;
		cISC4Occupant *propOccupant = prop->AsOccupant();
		cISCPropertyHolder *properties = propOccupant->AsPropertyHolder();
		if (propOccupant->IsOccupantGroup(0x5002) && properties->HasProperty(0x4a70d491))
		{
			uint8_t edge;
			if (prop->AsOccupant()->IsFlagSet(0x80))
				edge = prop->GetOrientation();
			else
				edge = (prop->GetOrientation() + 2) % 4;
			IntersectionInfo &side = intersection.sides[edge];
			if (side.type == 2)
			{
				if (!side.isOpen)
					prop->SetState(2);
				else if (side.timeLeft <= 0.75f)
					prop->SetState(1);
				else
					prop->SetState(0);
			}
		}
		else if (prop->AsOccupant()->IsOccupantGroup(0x5003))
		{
			int state = prop->GetState();
			if (!isTrainComing)
			{
				if (state != 2 && state != 1)
					prop->SetState(immediately ? 2 : 1);
			}
			else
			{
				if (state != 0 && state != 3)
					prop->SetState(immediately ? 0 : 3);
			}
		}
	}
	intersection.needsPropUpdate = false;
}
#pragma code_seg()
