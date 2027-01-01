#include <math.h>
#include <vector>
#include "cS3DVector3.h"
#include "cSTESurfaceWater.h"
#include "cSTETerrain.h"
#include "cSTETerrainView3D.h"
#include "SC4Point.h"

struct cCellPosition
{
	float x, z;
	void Set(float x_, float z_) { x = x_; z = z_; }
};
class cSTESelectedTerrainArea
{
public:
	bool MarkSelected(std::vector<SC4Point<int32_t> > &cells, int32_t color, bool clearPreviousSelections);   // 0x7516D0
};
class cLineIterator
{
public:
	cLineIterator() : count(0), index(0), x(0.0f), z(0.0f), stepX(0.0f), stepZ(0.0f) {}
	void Init(float x, float z, float directionX, float directionZ, unsigned int count);   // 0x649820
	bool GetNext(int &cellX, int &cellZ)
	{
		if (index >= count)
			return false;
		cellX = static_cast<int>(x);
		cellZ = static_cast<int>(z);
		++index;
		x += stepX;
		z += stepZ;
		return true;
	}
private:
	unsigned int count, index;
	float x, z;
	float stepX, stepZ;
};
#pragma code_seg(".text$00649820")
void cLineIterator::Init(float startX, float startZ, float directionX, float directionZ, unsigned int length)
{
	float absX = static_cast<float>(fabs(directionX));
	float absZ = static_cast<float>(fabs(directionZ));
	if (absX > absZ)
	{
		stepX = 1.0f;
		stepZ = absZ / absX;
	}
	else
	{
		if (absZ == 0.0f)
			stepX = 0.0f;
		else
			stepX = absX / absZ;
		stepZ = 1.0f;
	}
	if (directionX < 0.0f)
		stepX = -stepX;
	if (directionZ < 0.0f)
		stepZ = -stepZ;
	count = length;
	index = 0;
	x = startX;
	z = startZ;
}
#pragma code_seg()

// SC4GeometryUtilities
bool RayIntersectsBox(const cS3DVector3 &origin, const cS3DVector3 &direction, const cS3DVector3 &low, const cS3DVector3 &high, cS3DVector3 &hit);   // 0x5D6580
bool RayIntersectsTriangle(const cS3DVector3 &origin, const cS3DVector3 &direction, const cS3DVector3 &a, const cS3DVector3 &b, const cS3DVector3 &c, float *hitPosition);   // 0x5D6FF0

extern float gTerrainSizeX;                             // 0xB4C734
extern float gTerrainSizeZ;                             // 0xB4C730
extern float gCellsPerMeter;                            // 0xB0D72C
extern unsigned int gCellCountX, gCellCountZ;           // 0xB4C744
extern unsigned int gVertexCountX, gVertexCountZ;       // 0xB4C74C

// max(depth, 0) without a branch
inline float PositiveDepth(float depth) { return (static_cast<float>(fabs(depth)) + depth) * 0.5f; }

#pragma code_seg(".text$0075A230")
bool cSTETerrainView3D::Pick(const cS3DVector3 &origin, const cS3DVector3 &direction, SC4DrawContext *, float *hitPosition, bool includeWater)
{
	int x, z;
	cS3DVector3 low(0.0f, -32768.0f, 0.0f);
	cS3DVector3 high(gTerrainSizeX, 32768.0f, gTerrainSizeZ);
	cS3DVector3 hit;
	hit[0] = origin.x;
	hit[1] = origin.y;
	hit[2] = origin.z;
	if (RayIntersectsBox(origin, direction, low, high, hit))
	{
		float startX = (gTerrainSizeX * 0.5f > hit[0] ? hit[0] + 4.0f : hit[0] - 4.0f) * gCellsPerMeter;
		float startZ = (gTerrainSizeZ * 0.5f > hit[2] ? hit[2] + 4.0f : hit[2] - 4.0f) * gCellsPerMeter;
		bool isMostlyAlongZ = fabs(direction.z) > fabs(direction.x);
		const cSTETerrainVertex *vertices = terrain->vertices;
		cLineIterator line;
		std::vector<cSTEWaterVertex> &waterVertices = surfaceWater->vertices;    // the binary keeps the address of the member and reads it for each corner
		line.Init(startX, startZ, direction.x, direction.z, 0x300);
		cS3DVector3 corners[4];
		while (line.GetNext(x, z))
		{
			if (x < 0 || x >= gCellCountX || z < 0 || z >= gCellCountZ)
				return false;
			cCellPosition cells[3];
			if (isMostlyAlongZ)
			{
				cells[0].Set(x - 1, z);
				cells[1].Set(x, z);
				cells[2].Set(x + 1, z);
			}
			else
			{
				cells[0].Set(x, z - 1);
				cells[1].Set(x, z);
				cells[2].Set(x, z + 1);
			}
			for (int i = 0; i < 3; ++i)
			{
				x = static_cast<int>(cells[i].x);
				z = static_cast<int>(cells[i].z);
				if (x < 0 || z < 0)
					continue;
				int nextX = x + 1;
				int nextZ = z + 1;
				if (nextX < gVertexCountX && nextZ < gVertexCountZ)
				{
					int index = z * gVertexCountX + x;
					corners[0].x = corners[1].x = x * 16.0f;
					corners[0].z = corners[3].z = z * 16.0f;
					corners[1].z = corners[2].z = nextZ * 16.0f;
					corners[2].x = corners[3].x = nextX * 16.0f;
					corners[0].y = vertices[index].height;
					corners[1].y = vertices[index + gVertexCountX].height;
					corners[2].y = vertices[index + gVertexCountX + 1].height;
					corners[3].y = vertices[index + 1].height;
					if (includeWater)
					{
						corners[0][1] += PositiveDepth(waterVertices[index].depth);
						corners[1][1] += PositiveDepth(waterVertices[index + gVertexCountX].depth);
						corners[2][1] += PositiveDepth(waterVertices[index + gVertexCountX + 1].depth);
						corners[3][1] += PositiveDepth(waterVertices[index + 1].depth);
					}
					// 0x3000: the cell is split along the other diagonal
					if (vertices[index].flags & 0x3000
						? RayIntersectsTriangle(origin, direction, corners[0], corners[1], corners[3], hitPosition)
							|| RayIntersectsTriangle(origin, direction, corners[3], corners[1], corners[2], hitPosition)
						: RayIntersectsTriangle(origin, direction, corners[0], corners[1], corners[2], hitPosition)
							|| RayIntersectsTriangle(origin, direction, corners[0], corners[2], corners[3], hitPosition))
					{
						goto picked;
					}
				}
			}
		}
	}
	return false;
picked:
	if (isCellCursorUpdated)
	{
		std::vector<SC4Point<int32_t> > pickedCells;
		SC4Point<int32_t> cell(x, z);
		pickedCells.push_back(cell);
		cSTESelectedTerrainArea *area = selectedArea;
		area->MarkSelected(pickedCells, 2, true);
	}
	return true;
}
#pragma code_seg()
