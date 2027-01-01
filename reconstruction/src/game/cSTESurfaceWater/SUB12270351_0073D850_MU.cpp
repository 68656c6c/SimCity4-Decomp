#include <vector>
#include "cRZAutoRefCount.h"
#include "cISC4NeighborsSimulator.h"
#include "cSTESurfaceWater.h"
extern cISC4NeighborsSimulator *gNeighborsSimulator_0073D850;              // 0xB43D8C
// Water that does not flow in one of the three directions: the sea, a lake.
inline bool IsOpenWater_0073D850(const cSTEWaterVertex &vertex)
{
	return vertex.depth > 0.0f && (vertex.velocity.x == 0.0f || vertex.velocity.y == 0.0f || vertex.velocity.z == 0.0f);
}

#pragma code_seg(".text$0073D850")
void cSTESurfaceWater::UpdateNeighborConnections()
{
	cISC4NeighborsSimulator *connections = gNeighborsSimulator_0073D850;
	int startX[4];
	startX[1] = terrain->CellCountX() - 1;
	startX[0] = 0;
	startX[2] = 0;
	startX[3] = 0;
	int startZ[4] = { 0, 0, terrain->CellCountZ() - 1, 0 };
	int stepX[4] = { 1, 0, 1, 0 };
	int stepZ[4] = { 0, 1, 0, 1 };
	int outsideX[4] = { 0, 1, 0, -1 };
	int outsideZ[4] = { -1, 0, 1, 0 };
	for (int edge = 0; edge <= 3; ++edge)
	{
		int x = startX[edge];
		int z = startZ[edge];
		float deepest = 0.0f;
		int runEnd = 0;
		int runStart = 0;
		int deepestStep = 0;
		const cSTEWaterVertex *vertex = &vertices[terrain->GetVertIndex(x, z)];
		bool current = IsOpenWater_0073D850(*vertex);
		bool previous = current;
		bool connected = false;
		for (int step = 1; step < terrain->vertexCountX; ++step)
		{
			x += stepX[edge];
			z += stepZ[edge];
			vertex = &vertices[terrain->GetVertIndex(x, z)];
			bool next = IsOpenWater_0073D850(*vertex);
			if (next == current)
			{
				runEnd = step;
				if (next && x < terrain->cellCountX && z < terrain->cellCountZ)
				{
					float depth = vertex->depth;
					if (depth > deepest)
					{
						deepest = depth;
						deepestStep = step;
					}
					int neighbourX = x + outsideX[edge];
					int neighbourZ = z + outsideZ[edge];
					if (IsNavigable(x, z, 0, 0))
					{
						if (!connected)
							connected = connections->HasConnection(9, neighbourX, neighbourZ);
					}
					else
						connections->DeleteConnection(9, neighbourX, neighbourZ);
				}
				if (step % 64)
					continue;
			}
			if (current && !connected && runEnd - runStart >= 3)
			{
				int middle = (runEnd + runStart) / 2;
				int position = deepestStep;
				int connectionX = deepestStep * stepX[edge] + startX[edge];
				int connectionZ = deepestStep * stepZ[edge] + startZ[edge];
				if (previous && deepestStep - runStart < 3)
				{
					for (int distance = deepestStep - runStart; distance < 3; ++distance)
					{
						if (position >= middle)
							break;
						connectionX += stepX[edge];
						connectionZ += stepZ[edge];
						if (vertices[terrain->GetVertIndex(connectionX, connectionZ)].depth >= 30.0f)
							++position;
						else
						{
							connectionX -= stepX[edge];
							connectionZ -= stepZ[edge];
							break;
						}
					}
				}
				if (next && runEnd - position < 3)
				{
					for (int distance = runEnd - position; distance < 3; ++distance)
					{
						if (position <= middle)
							break;
						connectionX -= stepX[edge];
						connectionZ -= stepZ[edge];
						if (vertices[terrain->GetVertIndex(connectionX, connectionZ)].depth >= 30.0f)
							--position;
						else
						{
							connectionX += stepX[edge];
							connectionZ += stepZ[edge];
							break;
						}
					}
				}
				connections->CreateConnection(9, connectionX + outsideX[edge], connectionZ + outsideZ[edge], 0);
			}
			deepest = 0.0f;
			runEnd = step;
			runStart = step;
			deepestStep = step;
			previous = current;
			current = next;
			connected = false;
		}
	}
}
#pragma code_seg()
