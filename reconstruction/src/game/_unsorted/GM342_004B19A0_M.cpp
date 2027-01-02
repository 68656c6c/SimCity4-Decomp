#include "cISC4PropOccupant.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B19A0")
void cSC4TrafficNetworkMap::ReleaseIntersectionProps(std::vector<cISC4PropOccupant *> &props)
{
	for (std::vector<cISC4PropOccupant *>::iterator prop = props.begin(); prop != props.end(); ++prop)
	{
		if (*prop)
			(*prop)->Release();
	}
	props.clear();
}
#pragma code_seg()
