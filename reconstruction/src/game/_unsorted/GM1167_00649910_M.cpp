#include "cSC4PowerPoleOccupant.h"

#pragma code_seg(".text$00649910")
void cSC4PowerPoleOccupant::DrawConnection(cSC4PowerPoleOccupant *pole, bool draw)
{
	int32_t x, z;
	pole->GetCell(x, z);
	for (std::vector<tConnection>::iterator it = connections.begin(); it != connections.end(); ++it)
	{
		if (it->pole == pole)
		{
			// of the two poles only the one with the lower cell draws the wires
			bool owns = draw;
			if (owns)
			{
				int32_t otherX, otherZ;
				pole->GetCell(otherX, otherZ);
				if (cellZ < otherZ || (cellZ == otherZ && cellX < otherX))
					owns = true;
				else
					owns = false;
			}
			it->ownsWires = owns;
			return;
		}
	}
}
#pragma code_seg()
