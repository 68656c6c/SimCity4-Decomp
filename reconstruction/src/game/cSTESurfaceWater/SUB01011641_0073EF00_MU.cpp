#include <vector>
#include <algorithm>
#include <math.h>
#pragma intrinsic(sqrt)
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cRZTimer.h"
#include "SC4CellRegion.h"
#include "cISC4City.h"
#include "cSTETerrain.h"
#include "cSTESurfaceWater.h"

extern cISC4City *gCity_0073EF00;   // 0x00B43CEC

struct cNeighborFlows_0073EF00
{
	float values[8];
	float &operator[](int direction) { return values[direction]; }
};

static const float kMaxSedimentToDeposit = 0.1f;   // 0x00AB3B44

// (the width is read again after this test in the original)
inline bool IsInside_0073EF00(const cSTETerrain &terrain, int x, int z) { return (uint32_t)x < terrain.cellCountX && (uint32_t)z < terrain.cellCountZ; }

inline float GetSpeed_0073EF00(const cSTEWaterVertex &vertex)
{
	return sqrtf(vertex.velocity.x * vertex.velocity.x + vertex.velocity.y * vertex.velocity.y + vertex.velocity.z * vertex.velocity.z);
}
inline bool IsSlow_0073EF00(const cSTEWaterVertex &vertex) { return GetSpeed_0073EF00(vertex) <= 0.1f; }

// Moves water and the sediment in it to one neighbour cell.
inline void AddToNeighbor_0073EF00(cSTESurfaceWater &water, int neighbor, int next, float drop, float waterShare, float sedimentShare, float &sediment)
{
	if (!(drop > 0.0f))
		return;
	float &neighborDepth = water.vertices[neighbor].stepDepth[next];
	float &neighborSediment = water.vertices[neighbor].sediment;
	neighborDepth += drop * waterShare;
	float moved = drop * sedimentShare;
	sediment -= moved;
	neighborSediment += moved;
}
inline void MoveWater_0073EF00(cSTESurfaceWater &water, uint8_t open, int direction, int index, int next, float drop, float waterShare, float sedimentShare, float &sediment)
{
	if (open)
	{
		int neighbor = water.terrain->neighborOffsets[direction] + index;
		AddToNeighbor_0073EF00(water, neighbor, next, drop, waterShare, sedimentShare, sediment);
	}
}

// Water that wants to flow_0073EF00 over the edge in one direction, and what it adds to the flow_0073EF00 vector.
#define FLOW_TO_NEIGHBOR_0073EF00(isOpen, direction, dx, dz) \
				drop = 0.0f; \
				uint8_t isOpen = mask & (1 << direction); \
				if (isOpen) \
				{ \
					int neighbor = terrain->neighborOffsets[direction] + index; \
					drop = level - (terrain->vertices[neighbor].height + vertices[neighbor].stepDepth[current]); \
					if (drop < 0.0f) \
						drop = 0.0f; \
				} \
				else if (source <= 0.0f) \
					drop = depth; \
				drops[direction] = drop; \
				if (drop > 0.0f) \
				{ \
					total += drop; \
					slope.Set(dx, -drop, dz); \
					slope *= drop; \
					flow_0073EF00 += slope; \
				}

// One step of the surface water: new water at the sources, flow_0073EF00 to the eight neighbours with
// the sediment it carries, then the sea level and, every second step, the mean of both depths.
#pragma code_seg(".text$0073EF00")
void cSTESurfaceWater::UpdateFloodWaters()
{
    cRZTimer timer(4);
    timer.Start();
    int current = currentStep;
    int next = 1 - current;
    if (flowMarks.empty())
        flowMarks.resize(terrain->cellCountZ * terrain->cellCountX);
    SC4Rect<int32_t> *area = &region->mBounds;
    for (int x = area->left; x <= area->right; x++)
    {
        for (int z = area->top; z <= area->bottom; z++)
        {
            cSTEWaterVertex &cell = vertices[terrain->GetVertIndex(x, z)];
            float source = cell.source;
            if (source > 0.0f)
                cell.stepDepth[next] = source;
            // the original compares the old depth with 0 here and does the same in both cases
            else if (cell.stepDepth[current] > 0.0f)
                cell.stepDepth[next] = 0.0f;
            else
                cell.stepDepth[next] = 0.0f;
        }
    }
    for (int x = area->left; x <= area->right; x++)
    {
        for (int z = area->top; z <= area->bottom; z++)
        {
            int index = terrain->GetVertIndex(x, z);
            cSTEWaterVertex &cell = vertices[index];
            float source = cell.source;
            float depth = vertices[index].stepDepth[current];
            float level = depth + terrain->vertices[index].height;
            float &sediment = cell.sediment;
            if (depth > 0.0f)
            {
                uint8_t mask = terrain->GetNeighbors(x, z);
                float total = depth;
                cS3DVector3 flow_0073EF00(0.0f, 0.0f, 0.0f);
                float drop;
                cS3DVector3 slope;   // one object for all directions: a single group of slots
                cNeighborFlows_0073EF00 drops;
                FLOW_TO_NEIGHBOR_0073EF00(open0, 0, -16.0f, 0.0f)
                FLOW_TO_NEIGHBOR_0073EF00(open1, 1, -16.0f, -16.0f)
                FLOW_TO_NEIGHBOR_0073EF00(open2, 2, 0.0f, -16.0f)
                FLOW_TO_NEIGHBOR_0073EF00(open3, 3, 16.0f, -16.0f)
                FLOW_TO_NEIGHBOR_0073EF00(open4, 4, 16.0f, 0.0f)
                FLOW_TO_NEIGHBOR_0073EF00(open5, 5, 16.0f, 16.0f)
                FLOW_TO_NEIGHBOR_0073EF00(open6, 6, 0.0f, 16.0f)
                FLOW_TO_NEIGHBOR_0073EF00(open7, 7, -16.0f, 16.0f)
                if (flow_0073EF00.x == 0.0f && (flow_0073EF00.z == 0.0f || !(flow_0073EF00.y < 0.0f)))
                    cell.velocity.Set(0.0f, 0.0f, 0.0f);
                else
                {
                    double zz = flow_0073EF00.z * flow_0073EF00.z;
                    float xx = flow_0073EF00.x * flow_0073EF00.x;
                    float lengthSquared = flow_0073EF00.y * flow_0073EF00.y + xx + zz;
                    if (lengthSquared > 0.0f)
                    {
                        float inverseRun = -1.0f / sqrtf(xx + zz);
                        float speed = sqrtf(inverseRun * flow_0073EF00.y);
                        // codegen-only: that scale is a double and only x is scaled by it as a float is inferred from the order on the x87 stack.
                        double scale = speed / sqrtf(lengthSquared);
                        flow_0073EF00.x *= (float)scale;
                        flow_0073EF00.y *= scale;
                        flow_0073EF00.z *= scale;
                    }
                    cell.velocity = flow_0073EF00;
                }
                if (flow_0073EF00.x != 0.0f || flow_0073EF00.z != 0.0f)
                {
                    int targetX = x;
                    int targetZ = z;
                    if (flow_0073EF00.x < 0.0f)
                        targetX--;
                    if (flow_0073EF00.z < 0.0f)
                        targetZ--;
                    if (IsInside_0073EF00(*terrain, targetX, targetZ))
                    {
                        float mark = (1.0f - depth / total) * depth;
                        float &oldMark = flowMarks[terrain->cellCountX * targetZ + targetX];
                        if (mark > oldMark)
                        {
                            oldMark = mark;
                            bool diagonal = flow_0073EF00.z * flow_0073EF00.x < 0.0f;   // has its own stack slot
                            terrain->FlipInternalTriangulation(targetX, targetZ, diagonal);
                        }
                        else
                            oldMark *= 0.9f;
                    }
                }
                float waterShare = depth / total;
                float sedimentShare = sediment / total;
                // Direction 0 is MoveWater_0073EF00 written out, because of the line marked below.
                if (open0)
                {
                    int neighbor = terrain->neighborOffsets[0] + index;
                    if (drops[0] > 0.0f)
                    {
                        float &neighborDepth = vertices[neighbor].stepDepth[next];
                        float &neighborSediment = vertices[neighbor].sediment;
                        // codegen-only: the test with two equal arms is inferred; cl merges them, so the binary shows no trace of it.
                        // It settles the register of next and the stack slots.
                        if (open0)
                            neighborDepth += drops[0] * waterShare;
                        else
                            neighborDepth += drops[0] * waterShare;
                        float moved = drops[0] * sedimentShare;
                        sediment -= moved;
                        neighborSediment += moved;
                    }
                }
                MoveWater_0073EF00(*this, open1, 1, index, next, drops[1], waterShare, sedimentShare, sediment);
                MoveWater_0073EF00(*this, open2, 2, index, next, drops[2], waterShare, sedimentShare, sediment);
                MoveWater_0073EF00(*this, open3, 3, index, next, drops[3], waterShare, sedimentShare, sediment);
                MoveWater_0073EF00(*this, open4, 4, index, next, drops[4], waterShare, sedimentShare, sediment);
                MoveWater_0073EF00(*this, open5, 5, index, next, drops[5], waterShare, sedimentShare, sediment);
                MoveWater_0073EF00(*this, open6, 6, index, next, drops[6], waterShare, sedimentShare, sediment);
                MoveWater_0073EF00(*this, open7, 7, index, next, drops[7], waterShare, sedimentShare, sediment);
                vertices[index].stepDepth[next] += waterShare * depth;
                if (sediment > 0.0f && IsSlow_0073EF00(cell))
                {
                    float deposit = std::min(sediment, kMaxSedimentToDeposit);
                    terrain->vertices[index].height += deposit;
                    sediment -= deposit;
                }
            }
        }
    }
    gCity_0073EF00->GetEstablished();
    for (int x = area->left; x <= area->right; x++)
    {
        for (int z = area->top; z <= area->bottom; z++)
        {
            int index = terrain->GetVertIndex(x, z);
            float height = terrain->vertices[index].height;
            float &depth = vertices[index].stepDepth[next];
            float source = vertices[index].source;
            if (source > 0.0f)
            {
                if (source > depth)
                    depth = source;
            }
            else if (depth < 0.001f)
                depth = 0.0f;
            if (height < terrain->seaLevel)
                depth = terrain->seaLevel - height;
        }
    }
    currentStep = next;
    if (next == 0)
    {
        for (int x = area->left; x <= area->right; x++)
        {
            for (int z = area->top; z <= area->bottom; z++)
            {
                cSTEWaterVertex &cell = vertices[terrain->GetVertIndex(x, z)];
                float meanDepth = (cell.stepDepth[1] + cell.stepDepth[0]) * 0.5f;
                if (meanDepth < 0.01f)
                    meanDepth = 0.0f;
                else if (meanDepth < 1.0f)
                    meanDepth = 1.0f;
                cell.depth = meanDepth;
            }
        }
    }
}
#pragma code_seg()
