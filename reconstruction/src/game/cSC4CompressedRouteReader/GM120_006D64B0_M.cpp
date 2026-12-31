#include "cSC4CompressedRouteReader.h"

#pragma code_seg(".text$006D64B0")
void cSC4CompressedRouteReader::SetData(std::vector<uint8_t> *newRoute)
{
	route = newRoute;
	next = newRoute->begin();
	stepsLeft = 0;
	if (newRoute->empty())
		done = true;
	else
	{
		uint8_t head = *next++;
		cell.travelType = head & 0x3f;
		cell.x = *next++;
		cell.z = *next++;
		cell.isStep = 0;
		cell.entryEdge = 0xff;
		done = false;
	}
}
#pragma code_seg()
