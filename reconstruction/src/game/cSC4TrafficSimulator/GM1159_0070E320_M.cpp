#include "cSC4CompressedRouteReader.h"

struct cSC4TrafficSimulator_0070E320
{
	char pad_u1[0x58];
	char *cells;
	char pad_0x5c[0x130];
	int minX, minY, maxX, maxY;
	char pad_0x19c[0x608];
	int mode;
	bool ConfirmRoute(std::vector<uint8_t> &route);
};
#pragma code_seg(".text$0070E320")
bool cSC4TrafficSimulator_0070E320::ConfirmRoute(std::vector<uint8_t> &route)
{
	cSC4CompressedRouteReader reader;
	cSC4CompressedRouteReader::UncompressedData data;
	bool flag = mode == 1;
	reader.SetData(&route);
	if (!reader.GetNext(data))
		return false;
	{
		int x = data.x;
		int z = data.z;
		uint8_t edge = data.exitEdge;
		if (x >= minX && z >= minY && x <= maxX && z <= maxY && edge != 0xff)
		{
			uint8_t type = data.travelType;
			char *cell = cells + ((x << 8) | z) * 0x2e;
			int i = 0;
			do
			{
				if (type == data.nextTravelType)
				{
					if (((uint16_t *)cell)[type] & (1 << (edge + i * 4)))
						break;
				}
				else
				{
					if ((uint8_t)((uint16_t)(((uint16_t *)(cell + 0x12))[type] >> (edge << 2)) & 0xf) == data.nextTravelType)
						break;
				}
				++i;
			} while (i < 4);
			if (i == 4)
				return false;
		}
	}
	while (reader.GetNext(data))
	{
		int x = data.x;
		int z = data.z;
		if (x >= minX && z >= minY && x <= maxX && z <= maxY && data.exitEdge != 0xff)
		{
			char *cell = cells + ((x << 8) | z) * 0x2e;
			uint8_t type = data.travelType;
			uint8_t nextType = data.nextTravelType;
			if (type == nextType)
			{
				if (!(((uint16_t *)cell)[type] & (1 << (data.exitEdge + data.entryEdge * 4))))
				{
					uint8_t flags = cell[0x2c];
					if (!(flags & 2))
					{
						if (!(flags & 4))
							return false;
						if (flag)
							return false;
					}
				}
			}
			else
			{
				if (flag)
					return false;
				if ((((uint16_t *)(cell + 0x12))[type] >> (data.exitEdge << 2) & 0xf) != nextType)
					return false;
			}
		}
	}
	return true;
}
#pragma code_seg()
