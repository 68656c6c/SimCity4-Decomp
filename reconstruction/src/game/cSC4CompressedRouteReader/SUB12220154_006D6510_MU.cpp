#include "cSC4CompressedRouteReader.h"

extern const int kStepX_006D6510[4];   // 0xAB20D8
extern const int kStepZ_006D6510[4];   // 0xAB20E8
inline int AbsValue_006D6510(int value) { int result = value; if (result < 0) result = -result; return result; }
#pragma code_seg(".text$006D6510")
bool cSC4CompressedRouteReader::GetNext(UncompressedData &data)
{
	if (done)
		return false;
	data = cell;
	if (stepsLeft == 0)
	{
		if (next == route->end())
		{
			done = true;
			data.exitEdge = 0xff;
			data.nextTravelType = data.travelType;
			return true;
		}
		uint8_t head = *next++;
		cell.travelType = head & 0x3f;
		data.nextTravelType = head & 0x3f;
		if (head & 0x40)
		{
			stepsLeft = *next++;
			stepIndex = 3;
			cell.leavesStop = 0;
			if (stepsLeft == 0)
			{
				done = true;
				data.nextTravelType = data.travelType;
				data.exitEdge = 0xff;
				return true;
			}
		}
		else
		{
			cell.x = *next++;
			cell.z = *next++;
			cell.leavesStop = head >> 7;
			cell.isStep = 0;
			int dx = cell.x - data.x;
			int dz = cell.z - data.z;
			if (dx != 0 && dz != 0)
			{
				if (AbsValue_006D6510(dx) > AbsValue_006D6510(dz))
					dz = 0;
				else
					dx = 0;
			}
			if (dx > 1)
			{
				cell.isStep = 0;
				dx = 1;
			}
			else if (dx < -1)
			{
				cell.isStep = 0;
				dx = -1;
			}
			else if (dz > 1)
			{
				cell.isStep = 0;
				dz = 1;
			}
			else if (dz < -1)
			{
				cell.isStep = 0;
				dz = -1;
			}
			else
			{
				cell.isStep = 0;
				dz = 1;
			}
			if (dx == 0)
			{
				if (dz < 0)
					data.exitEdge = 1;
				else
					data.exitEdge = 3;
			}
			else if (dz == 0)
			{
				if (dx < 0)
					data.exitEdge = 0;
				else
					data.exitEdge = 2;
			}
			else
			{
				cell.isStep = 0;
				data.exitEdge = 0xff;
				data.entryEdge = 0xff;
			}
			if (data.exitEdge != 0xff)
				cell.entryEdge = (data.exitEdge - 2) & 3;
			return true;
		}
	}
	stepIndex = (stepIndex + 1) & 3;
	if (stepIndex == 0)
		stepBits = *next++;
	uint8_t edge = stepBits & 3;
	data.exitEdge = edge;
	cell.entryEdge = (edge - 2) & 3;
	stepBits >>= 2;
	--stepsLeft;
	cell.x += kStepX_006D6510[edge];
	cell.z += kStepZ_006D6510[edge];
	cell.isStep = 1;
	data.nextTravelType = cell.travelType;
	return true;
}
#pragma code_seg()
