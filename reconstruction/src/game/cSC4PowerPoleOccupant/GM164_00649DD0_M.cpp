#include "cSC4PowerPoleOccupant.h"

#pragma code_seg(".text$00649DD0")
bool cSC4PowerPoleOccupant::GetWireCellsToPole(cSC4PowerPoleOccupant *pole, std::vector<SC4Point<uint32_t> > &cells)
{
	for (uint32_t i = 0; i < connections.size(); i++)
	{
		if (connections[i].pole == pole)
			return GetWireCells(i, cells);
	}
	return false;
}
#pragma code_seg()
