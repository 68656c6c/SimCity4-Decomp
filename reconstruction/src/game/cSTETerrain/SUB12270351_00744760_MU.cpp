
// the game's fast rounding; expanded in the original
inline int RoundDown_007467F0(float value)
{
	float biased = (value - 0.5f) + 12582912.0f;
	int result = *reinterpret_cast<int *>(&biased) - 0x4b400000;
	if (value == (float)(result + 1))
		result = result + 1;
	return result;
}

void __cdecl PostMessage_007467F0(unsigned int type, int data1, int data2, int data3, int data4);   // 0x743380

#include <math.h>
#include "SC4MessageIDs.h"
#include "cSTETerrain.h"
#include "cSTESurfaceWater.h"
// 0x741710 as in the integrated source, expanded here: bit i is set when neighbour i lies inside the terrain
inline unsigned char GetNeighbors_00744760(int x, int z, unsigned int cellCountX, unsigned int cellCountZ)
{
	unsigned char neighbors = 0xff;
	if (x < 1)
		neighbors = 0x7c;
	if ((unsigned int)x >= cellCountX)
		neighbors &= 0xc7;
	if (z < 1)
		neighbors &= 0xf1;
	if ((unsigned int)z >= cellCountZ)
		neighbors &= 0x1f;
	return neighbors;
}

// codegen-only: the body of 0x744760 as in the integrated source; with it in view cl compares floodIteration as the original does
#pragma code_seg(".text$00744760")
int32_t cSTETerrain::GetNeighborWithLowestWaterLevel(int32_t vertex)
{
	int x = vertex % vertexCountX;
	int z = vertex / vertexCountX;
	unsigned char neighbors = GetNeighbors_00744760(x, z, cellCountX, cellCountZ);
	float largestDrop = 0.0f;
	int lowest = -1;
	float level = vertices[vertex].height + surfaceWater->vertices[vertex].depth;
	static float diagonal = (float)sqrt(2.0);
	int i;
	for (i = 0; i < 8; i += 2)
	{
		if (neighbors & (1 << i))
		{
			int neighbor = vertex + neighborOffsets[i];
			float drop = level - (vertices[neighbor].height + surfaceWater->vertices[neighbor].depth);
			if (drop > largestDrop)
			{
				largestDrop = drop;
				lowest = i;
			}
		}
	}
	float largestDiagonalDrop = diagonal * largestDrop;
	for (i = 1; i < 8; i += 2)
	{
		if (neighbors & (1 << i))
		{
			int neighbor = vertex + neighborOffsets[i];
			float drop = level - (vertices[neighbor].height + surfaceWater->vertices[neighbor].depth);
			if (drop > largestDiagonalDrop)
			{
				largestDiagonalDrop = drop;
				lowest = i;
			}
		}
	}
	return lowest;
}
inline bool IsBorderVertex_007467F0(const cSTETerrain *terrain, unsigned int vertex)
{
	unsigned int z = vertex / terrain->vertexCountX;
	unsigned int x = vertex - terrain->vertexCountX * z;
	return x == 0 || x == terrain->cellCountX || z == 0 || z == terrain->cellCountZ;
}
#pragma code_seg(".text$007467F0")
// one step of the flood: every vertex of the region gives half of the difference to its lowest neighbour, then the region grows by one
void cSTETerrain::DoFloodFlowStep()
{
	static int dryStartIteration = RoundDown_007467F0(350.0f);
	if (floodIteration > 500)
	{
		isFlooding = false;
		RestoreWaterLevelsFromTempArray(bounds);
		SC4Rect<int32_t> &region = floodRegion;
		PostMessage_007467F0(kSC4MessageWaterHeightsChanged, (region.left << 16) + region.right, (region.top << 16) + region.bottom, 0, 0);
		RedisplayTerrain(false, true, region, 0);
		return;
	}
	for (int z = floodRegion.top; z < floodRegion.bottom; z++)
	{
		unsigned int vertex = vertexCountX * z + floodRegion.left;
		for (int x = floodRegion.left; x < floodRegion.right; x++, vertex++)
		{
			if (floodIteration > dryStartIteration)
				surfaceWater->vertices[vertex].depth -= (surfaceWater->vertices[vertex].depth - normalWaterLevels[vertex]) * 0.01f;
			int neighbor;            // the direction first, then the vertex; -1 at the border, where the water runs off the map
			float amount;
			const std::vector<cSTEWaterVertex> *borderWater;   // set and read only at the border
			if (IsBorderVertex_007467F0(this, vertex))
			{
				borderWater = &surfaceWater->vertices;
				neighbor = -1;
			}
			else
			{
				neighbor = GetNeighborWithLowestWaterLevel(vertex);
				if (neighbor < 0)
					continue;
			}
			if (neighbor < 0)
				amount = (*borderWater)[vertex].depth;
			else
			{
				neighbor = neighborOffsets[neighbor] + vertex;
				amount = ((vertices[vertex].height + surfaceWater->vertices[vertex].depth) - (vertices[neighbor].height + surfaceWater->vertices[neighbor].depth)) * 0.5f;
				if (amount > surfaceWater->vertices[vertex].depth)
					amount = surfaceWater->vertices[vertex].depth;
			}
			if (amount > 0.0f)
			{
				if (neighbor >= 0 && vertices[neighbor].height > seaLevel)
					surfaceWater->vertices[neighbor].depth += amount;
				surfaceWater->vertices[vertex].depth -= amount;
			}
		}
	}

	SC4Rect<int32_t> &region = floodRegion;
	region.top--;
	region.left--;
	region.right++;
	region.bottom++;
	if (region.top < 0)
		region.top = 0;
	if (region.left < 0)
		region.left = 0;
	if (region.right > (int)cellCountX)
		region.right = cellCountX;
	if (region.bottom > (int)cellCountZ)
		region.bottom = cellCountZ;
	floodIteration++;
	PostMessage_007467F0(kSC4MessageWaterHeightsChanged, (region.left << 16) + region.right, (region.top << 16) + region.bottom, 0, 0);
	RedisplayTerrain(false, true, region, 0);
}
#pragma code_seg()
