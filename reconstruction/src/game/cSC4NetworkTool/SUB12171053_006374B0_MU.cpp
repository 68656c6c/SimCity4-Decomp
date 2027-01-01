// cSC4NetworkTool::GetElevationForReferencePlaneVertex and ComputeReferencePlaneForVertexMovement
#include <list>
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cISC4LotManager.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISTETerrain.h"
#include "cS3DVector3.h"
#include "cSC4NetworkTool.h"
#include "tCellPoint.h"

extern const int kEndCornersA_00AA8AE0[8][2];
extern const int kEndCornersB_00AA8AA0[8][2];
void TriangleToPlaneEquation_00637780(const cS3DVector3* p0, const cS3DVector3* p1, const cS3DVector3* p2, float* plane);

extern int DAT_00aa8a7c_00637780[4];   // z step to the cells around a vertex
extern int DAT_00aa8a8c_00637780[4];   // x step

#pragma code_seg(".text$006374B0")
// The height of the terrain at a vertex. It is fixed where a lot stands on it or where a network that is not solved again lies beside it.
void cSC4NetworkTool::GetElevationForReferencePlaneVertex(int32_t vertex, float& elevation, bool& isFixed)
{
	uint32_t x = (uint32_t)vertex % vertexCountX;
	uint32_t z = (uint32_t)vertex / vertexCountX;
	isFixed = false;
	elevation = terrain->GetAltitude(vertex);
	float lowest, highest;
	lotManager->GetLotVertexAltitudeAdjustmentRange(x, z, lowest, highest);
	if (highest == 0.0f)
	{
		isFixed = true;
		return;
	}
	std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > unused;
	for (int i = 0; i < 4; ++i)
	{
		uint32_t cellX = DAT_00aa8a8c_00637780[i] + x;
		uint32_t cellZ = DAT_00aa8a7c_00637780[i] + z;
		if (cellX < cellCountX && cellZ < cellCountZ)
		{
			unsigned long cellKey = (cellZ << 16) + cellX;
			if (cellsToBeSolved.find(cellKey) == cellsToBeSolved.end())
			{
				cRZAutoRefCount<cISC4Occupant> occupant;
				if (occupantManager->GetFirstOccupantByStandardCityCell(*occupant.AsPPObj(), cellX, cellZ, networkFilter))
				{
					cRZAutoRefCount<cISC4NetworkOccupant> network;
					occupant->QueryInterface(0xa821ef94, network.AsPPVoid());
					if (network->HasAnyNetworkFlag(filterNetworks))
					{
						isFixed = true;
						return;
					}
				}
			}
		}
	}
}

#pragma code_seg(".text$00637780")
// The plane (a, b, c, d) through the end corners of two steps of the network. A height of zero or less is replaced by the terrain height at that end.
void cSC4NetworkTool::ComputeReferencePlaneForVertexMovement(float *plane, int32_t firstStep, int32_t lastStep, float firstHeight, float lastHeight)
{
    int firstCell = steps[firstStep].first;
    int lastCell = steps[lastStep].first;
    int direction = straightStepCount > 0 ? majorDirection : minorDirection;
    int opposite = (direction + 4) % 8;
    const SC4Point<uint32_t>& start = draggedCells[firstCell];
    const SC4Point<uint32_t>& end = draggedCells[lastCell];
    tCellPoint startCorners[2], endCorners[2];
    bool fixed = false;

    startCorners[0].x = kEndCornersA_00AA8AE0[direction][0] + start.x;
    startCorners[0].z = kEndCornersA_00AA8AE0[direction][1] + start.y;
    startCorners[1].x = kEndCornersB_00AA8AA0[direction][0] + start.x;
    startCorners[1].z = kEndCornersB_00AA8AA0[direction][1] + start.y;
    endCorners[0].x = kEndCornersA_00AA8AE0[opposite][0] + end.x;
    endCorners[0].z = kEndCornersA_00AA8AE0[opposite][1] + end.y;
    endCorners[1].x = kEndCornersB_00AA8AA0[opposite][0] + end.x;
    endCorners[1].z = kEndCornersB_00AA8AA0[opposite][1] + end.y;

    cS3DVector3 points[4];
    for (int side = 0; side < 2; ++side)
    {
        points[side].x = startCorners[side].x * cellSize;
        points[side].z = startCorners[side].z * cellSize;
        points[side + 2].x = endCorners[side].x * cellSize;
        points[side + 2].z = endCorners[side].z * cellSize;
    }

    float elevationB, elevationA;
    float startHeight, endHeight;
    if (firstHeight <= 0.0f)
    {
        int vertexA = (int)vertexCountX * startCorners[0].z + startCorners[0].x;
        int vertexB = (int)vertexCountX * startCorners[1].z + startCorners[1].x;
        GetElevationForReferencePlaneVertex(vertexA, elevationA, fixed);
        if (fixed)
            startHeight = elevationA;
        else
        {
            GetElevationForReferencePlaneVertex(vertexB, elevationB, fixed);
            if (fixed)
                startHeight = elevationB;
            else
                startHeight = (elevationA + elevationB) * 0.5f;
        }
    }
    else
        startHeight = firstHeight;

    if (lastHeight <= 0.0f)
    {
        int vertexA = (int)vertexCountX * endCorners[0].z + endCorners[0].x;
        int vertexB = (int)vertexCountX * endCorners[1].z + endCorners[1].x;
        GetElevationForReferencePlaneVertex(vertexA, elevationA, fixed);
        if (fixed)
            endHeight = elevationA;
        else
        {
            GetElevationForReferencePlaneVertex(vertexB, elevationB, fixed);
            if (fixed)
                endHeight = elevationB;
            else
                endHeight = (elevationA + elevationB) * 0.5f;
        }
    }
    else
        endHeight = lastHeight;

    points[0].y = startHeight;
    points[1].y = startHeight;
    points[2].y = endHeight;
    points[3].y = endHeight;
    if (firstStep == lastStep && firstStep >= straightStepCount)
    {
        plane[0] = plane[2] = 0.0f;
        plane[1] = 1.0f;
        plane[3] = -startHeight;
        return;
    }
    TriangleToPlaneEquation_00637780(&points[0], &points[1], &points[2], plane);
}
#pragma code_seg()
