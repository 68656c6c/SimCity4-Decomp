// Collects the cells and the terrain vertices around the network being placed (function and most member names inferred).
#include <vector>
#include "cISTETerrain.h"
#include "cSC4NetworkTool.h"

// The affected columns of one vertex row, 0xb460e8.
struct tRowSpan_00636AB0
{
	short first, last;
};
extern tRowSpan_00636AB0 gRowSpans_00636AB0[];

#pragma code_seg(".text$00636AB0")
void cSC4NetworkTool::ComputeInitialSmoothingSet(int32_t radius)
{
	cellsToBeSolved.clear();
	fixedVertices.clear();

	if (totalStepCount == straightStepCount && solvedCells.size() == totalStepCount)
	{
		int minX = 10000, maxX = -1, minZ = 10000, maxZ = -1;
		for (int segment = 0; segment < validStepCount; ++segment)
		{
			for (uint32_t i = steps[segment].first; i <= steps[segment].last; ++i)
			{
				int x = draggedCells[i].x;
				int z = draggedCells[i].y;
				if (x < minX)
					minX = x;
				if (x > maxX)
					maxX = x;
				if (z < minZ)
					minZ = z;
				if (z > maxZ)
					maxZ = z;
			}
		}
		minX -= radius;
		maxX += radius + 1;
		minZ -= radius;
		maxZ += radius + 1;
		if (minX < 0)
			minX = 0;
		if (minZ < 0)
			minZ = 0;
		if (maxX > cellCountX)
			maxX = vertexCountX - 1;
		if (maxZ > cellCountZ)
			maxZ = vertexCountZ - 1;
		for (int z = minZ; z <= maxZ; ++z)
		{
			for (int x = minX; x <= maxX; ++x)
			{
				unsigned long cellKey = (z << 16) + x;
				cSC4NetworkCellInfo *info = GetCellInfo(cellKey);
				if (info && !info->isTunnel)
					cellsToBeSolved.insert(cellKey);
				if (x == minX || x == maxX || z == minZ || z == maxZ)
				{
					if (x != 0 && x != vertexCountX - 1 && z != 0 && z != vertexCountZ - 1)
						fixedVertices.insert(terrain->GetVertIndex(x, z));
				}
			}
		}
	}
	else if (solvedCells.size() != 0)
	{
		int minZ = 10000, maxZ = -1;
		for (uint32_t row = 0; row < vertexCountZ; ++row)
		{
			gRowSpans_00636AB0[row].first = 10000;
			gRowSpans_00636AB0[row].last = -1;
		}
		for (std::vector<tSolvedCell>::iterator tile = solvedCells.begin(); tile != solvedCells.end(); ++tile)
		{
			cSC4NetworkCellInfo *info = GetCellInfo(tile->cellKey);
			if (info)
			{
				int x = info->x;
				int z = info->z;
				int firstRow = z - radius;
				int lastRow = z + radius + 1;
				if (firstRow < 0)
					firstRow = 0;
				if (lastRow >= vertexCountZ)
					lastRow = vertexCountZ - 1;
				if (minZ > firstRow)
					minZ = firstRow;
				if (maxZ < lastRow)
					maxZ = lastRow;
				int firstColumn = x - radius;
				int lastColumn = x + radius + 1;
				if (firstColumn < 0)
					firstColumn = 0;
				if (lastColumn >= vertexCountX)
					lastColumn = vertexCountX - 1;
				for (int row = firstRow; row <= lastRow; ++row)
				{
					if (gRowSpans_00636AB0[row].first > firstColumn)
						gRowSpans_00636AB0[row].first = firstColumn;
					if (gRowSpans_00636AB0[row].last < lastColumn)
						gRowSpans_00636AB0[row].last = lastColumn;
				}
			}
		}

		for (int z = minZ; z < maxZ; ++z)
		{
			int last = gRowSpans_00636AB0[z].last;
			for (int x = gRowSpans_00636AB0[z].first; x < last; ++x)
			{
				unsigned long cellKey = (z << 16) + x;
				cSC4NetworkCellInfo *info = GetCellInfo(cellKey);
				if (info && !info->isTunnel)
					cellsToBeSolved.insert(cellKey);
			}
		}

		if (minZ != 0)
		{
			for (int x = gRowSpans_00636AB0[minZ].first; x <= gRowSpans_00636AB0[minZ].last; ++x)
			{
				if (x != 0 && x != vertexCountX - 1)
					fixedVertices.insert(terrain->GetVertIndex(x, minZ));
			}
		}
		if (maxZ != vertexCountZ - 1)
		{
			for (int x = gRowSpans_00636AB0[maxZ].first; x <= gRowSpans_00636AB0[maxZ].last; ++x)
			{
				if (x != 0 && x != vertexCountX - 1)
					fixedVertices.insert(terrain->GetVertIndex(x, maxZ));
			}
		}

		for (int z = minZ + 1; z <= maxZ - 1; ++z)
		{
			int first = gRowSpans_00636AB0[z].first;
			int last = gRowSpans_00636AB0[z].last;
			if (gRowSpans_00636AB0[z].last < 0)
				continue;
			int bounds[4];
			bounds[0] = gRowSpans_00636AB0[z - 1].first;
			bounds[1] = gRowSpans_00636AB0[z - 1].last;
			bounds[2] = gRowSpans_00636AB0[z + 1].first;
			bounds[3] = gRowSpans_00636AB0[z + 1].last;
			if (bounds[1] >= 0 && bounds[3] >= 0)
			{
				if (first != 0)
					fixedVertices.insert(terrain->GetVertIndex(first, z));
				if (last != vertexCountX - 1)
					fixedVertices.insert(terrain->GetVertIndex(last, z));
				for (int i = 0; i < 4; ++i)
				{
					int bound = bounds[i];
					if (bound > first && bound < last)
					{
						if (i & 1)
						{
							for (int x = bound; x < last; ++x)
								fixedVertices.insert(terrain->GetVertIndex(x, z));
						}
						else
						{
							for (int x = first + 1; x <= bound; ++x)
								fixedVertices.insert(terrain->GetVertIndex(x, z));
						}
					}
				}
			}
			else
			{
				for (int x = first != 0 ? first : 1; x <= last && x < vertexCountX - 1; ++x)
					fixedVertices.insert(terrain->GetVertIndex(x, z));
			}
		}
	}
}
#pragma code_seg()
