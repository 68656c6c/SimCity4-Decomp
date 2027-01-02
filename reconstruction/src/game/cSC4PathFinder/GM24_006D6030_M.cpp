#include "cSC4PathFinder.h"
#include "cSC4TrafficSimulator.h"

#pragma code_seg(".text$006D6030")
float cSC4PathFinder::GetTripLengthScaledForDisplay()
{
	return trafficSimulator->GetTripScaleForDisplay() * tripLength;
}
#pragma code_seg()
