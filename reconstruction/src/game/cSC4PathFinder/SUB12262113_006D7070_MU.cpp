#include "cSC4PathFinder.h"
#include "cSC4TrafficSimulator.h"

typedef cSC4PathFinder::TripNode TripNode;

// codegen-only: __forceinline on two of the helpers (GetDirection does not need it); the binary has them expanded at every use, plain inline left calls (AppendCell for certain)
__forceinline void AppendCell(cSC4PathFinder *finder, std::vector<uint8_t> &data, const TripNode *node)
{
	if (finder->IsInCity(node->x, node->z))
	{
		data.push_back((uint8_t)node->x);
		data.push_back((uint8_t)node->z);
	}
	else
	{
		int32_t cellX, cellZ;
		finder->trafficSimulator->GetNeighborConnectionInnerCell(node->x, node->z, cellX, cellZ);
		data.push_back((uint8_t)cellX);
		data.push_back((uint8_t)cellZ);
	}
}

// a run of steps of one type: marker, step count, four directions per byte
__forceinline void AppendSteps(std::vector<uint8_t> &data, uint8_t type, const uint8_t &stepCount, const uint8_t *steps)
{
	data.push_back(type | 0x40);
	data.push_back(stepCount);
	data.insert(data.end(), steps, steps + (stepCount >> 2) + ((stepCount & 3) != 0));
}

inline bool GetDirection(short stepX, short stepZ, int &direction)
{
	if (stepX == 0)
	{
		if (stepZ == -1)
			direction = 1;
		else if (stepZ == 1)
			direction = 3;
		else
			return false;
	}
	else if (stepZ == 0)
	{
		if (stepX == -1)
			direction = 0;
		else if (stepX == 1)
			direction = 2;
		else
			return false;
	}
	else
		return false;
	return true;
}

#pragma code_seg(".text$006D7070")
void cSC4PathFinder::GetCompressedRoute(std::vector<uint8_t> &compressedRoute, uint32_t &travelTypeFlags)
{
	compressedRoute.clear();
	travelTypeFlags = 0;
	const TripNode *node = lastNode;
	if (!node)
		return;
	int nodeCount = 0;
	do
	{
		node = node->previous;
		++nodeCount;
	}
	while (node);

	std::vector<const TripNode *> nodes(nodeCount, static_cast<const TripNode *>(0));
	for (node = lastNode; node; node = node->previous)
		nodes[--nodeCount] = node;

	std::vector<const TripNode *>::iterator next = nodes.begin();
	node = *next++;
	compressedRoute.push_back(node->travelType);
	travelTypeFlags |= 1 << node->travelType;
	AppendCell(this, compressedRoute, node);

	uint8_t type = node->travelType;
	uint8_t stepCount = 0;
	uint8_t steps[256];
	for (; next != nodes.end(); ++next)
	{
		short previousX = node->x;
		short previousZ = node->z;
		node = *next;
		short stepX = node->x - previousX;
		short stepZ = node->z - previousZ;
		int direction;
		if (GetDirection(stepX, stepZ, direction))
		{
			if (stepCount == 255 || node->travelType != type)
			{
				if (stepCount)
				{
					AppendSteps(compressedRoute, type, stepCount, steps);
					stepCount = 0;
				}
				type = node->travelType;
				travelTypeFlags |= 1 << type;
			}
			int shift = (stepCount & 3) * 2;
			if (shift == 0)
				steps[stepCount >> 2] = direction;
			else
				steps[stepCount >> 2] |= direction << shift;
			++stepCount;
		}
		else
		{
			if (stepCount)
			{
				AppendSteps(compressedRoute, type, stepCount, steps);
				stepCount = 0;
			}
			uint8_t jumpFlag = 0x80;
			if (IsInCity(previousX, previousZ) && !(trafficSimulator->GetCellConnections(previousX, previousZ).flags & cSC4TrafficSimulator::CellConnections::kHasFerry))
				jumpFlag = 0;
			compressedRoute.push_back(node->travelType | jumpFlag);
			AppendCell(this, compressedRoute, node);
			type = node->travelType;
			travelTypeFlags |= 1 << type;
		}
	}
	if (stepCount)
		AppendSteps(compressedRoute, type, stepCount, steps);
}
#pragma code_seg()
