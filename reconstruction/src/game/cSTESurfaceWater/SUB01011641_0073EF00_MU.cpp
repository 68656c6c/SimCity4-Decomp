#include <vector>
#include <algorithm>
#include <math.h>
#pragma intrinsic(sqrt)
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cRZTimer.h"
#include "SC4CellRegion.h"

struct cTerrainVertex
{
	float height;
	char pad_0x04[0x20];
};
struct cWaterCell_0073EF00
{
	float meanDepth;      // +0x00, of both steps; the depth that the rest of the game reads
	float source;         // +0x04
	float depth[2];       // +0x08, old and new step
	cS3DVector3 velocity;    // +0x10
	float sediment;       // +0x1c
	float field_0x20;
	float GetSpeed_0073EF00() const { return sqrtf(velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z); }
	bool IsSlow() const { return GetSpeed_0073EF00() <= 0.1f; }
};

#define SLOT_0073EF00(n) virtual void vfn_##n();
#define SLOT4_0073EF00(n) SLOT_0073EF00(n##0) SLOT_0073EF00(n##4) SLOT_0073EF00(n##8) SLOT_0073EF00(n##c)
#define SLOT16(n) SLOT4_0073EF00(n##0) SLOT4_0073EF00(n##4) SLOT4_0073EF00(n##8) SLOT4_0073EF00(n##c)
class cSTETerrain
{
public:
	SLOT4_0073EF00(0x0) SLOT4_0073EF00(0x1) SLOT_0073EF00(0x20)
	virtual int GetVertIndex(int x, int z);                   // +0x24
	SLOT_0073EF00(0x28) SLOT_0073EF00(0x2c) SLOT4_0073EF00(0x3) SLOT4_0073EF00(0x4) SLOT4_0073EF00(0x5) SLOT4_0073EF00(0x6) SLOT4_0073EF00(0x7)
	SLOT4_0073EF00(0x8) SLOT4_0073EF00(0x9) SLOT4_0073EF00(0xa) SLOT4_0073EF00(0xb) SLOT4_0073EF00(0xc) SLOT4_0073EF00(0xd) SLOT4_0073EF00(0xe) SLOT4_0073EF00(0xf)
	SLOT4_0073EF00(0x10) SLOT4_0073EF00(0x11) SLOT4_0073EF00(0x12) SLOT4_0073EF00(0x13) SLOT4_0073EF00(0x14) SLOT4_0073EF00(0x15) SLOT4_0073EF00(0x16) SLOT_0073EF00(0x170)
	virtual void FlipInternalTriangulation(int x, int z, bool diagonal);  // +0x174
	uint8_t GetNeighborFlags(int x, int z);                      // 0x00741710
	// (the width is read again after this test in the original)
	bool IsInside(int x, int z) const { return (uint32_t)x < mWidth && (uint32_t)z < mDepth; }

	char pad_0x04[0x24];
	uint32_t mWidth;             // +0x28
	uint32_t mDepth;             // +0x2c
	char pad_0x30[0x3c];
	std::vector<cTerrainVertex> mVertices;   // +0x6c
	char pad_0x78[4];
	float mSeaLevel;             // +0x7c
	char pad_0x80[4];
	int mNeighborOffsets[8];     // +0x84
};
class cISC4City
{
public:
	SLOT4_0073EF00(0x0) SLOT4_0073EF00(0x1) SLOT4_0073EF00(0x2) SLOT4_0073EF00(0x3) SLOT4_0073EF00(0x4) SLOT_0073EF00(0x50) SLOT_0073EF00(0x54)
	virtual bool GetEstablished();     // +0x58
};
extern cISC4City *gCity_0073EF00;   // 0x00B43CEC
#undef SLOT
#undef SLOT4
#undef SLOT16

class cFloatVector_0073EF00 : public std::vector<float>
{
public:
	void Resize(uint32_t count, const float &value);   // 0x00464130
	void Resize(uint32_t count) { Resize(count, 0.0f); }
};
struct cNeighborFlows_0073EF00
{
	float values[8];
	float &operator[](int direction) { return values[direction]; }
};

static const float kMaxSedimentToDeposit = 0.1f;   // 0x00AB3B44

class cSTESurfaceWater
{
public:
	void Simulate();
private:
	// Moves water and the sediment in it to one neighbour cell.
	void AddToNeighbor_0073EF00(int neighbor, int next, float drop, float waterShare, float sedimentShare, float &sediment)
	{
		if (!(drop > 0.0f))
			return;
		float &neighborDepth = mCells[neighbor].depth[next];
		float &neighborSediment = mCells[neighbor].sediment;
		neighborDepth += drop * waterShare;
		float moved = drop * sedimentShare;
		sediment -= moved;
		neighborSediment += moved;
	}
	void MoveWater_0073EF00(uint8_t open, int direction, int index, int next, float drop, float waterShare, float sedimentShare, float &sediment)
	{
		if (open)
		{
			int neighbor = mTerrain->mNeighborOffsets[direction] + index;
			AddToNeighbor_0073EF00(neighbor, next, drop, waterShare, sedimentShare, sediment);
		}
	}

	char pad_0x00[0x14];
	cRZAutoRefCount<cSTETerrain> mTerrain;     // +0x14
	std::vector<cWaterCell_0073EF00> mCells;   // +0x18
	cFloatVector_0073EF00 mFlowMarks;   // +0x24
	char pad_0x30[8];
	int mCurrent;              // +0x38, which of the two depths is the old one
	SC4CellRegion<int32_t> *mRegion;   // +0x3c
};

// Water that wants to flow_0073EF00 over the edge in one direction, and what it adds to the flow_0073EF00 vector.
#define FLOW_TO_NEIGHBOR_0073EF00(isOpen, direction, dx, dz) \
				drop = 0.0f; \
				uint8_t isOpen = mask & (1 << direction); \
				if (isOpen) \
				{ \
					int neighbor = mTerrain->mNeighborOffsets[direction] + index; \
					drop = level - (mTerrain->mVertices[neighbor].height + mCells[neighbor].depth[current]); \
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
void cSTESurfaceWater::Simulate()
{
    cRZTimer timer(4);
    timer.Start();
    int current = mCurrent;
    int next = 1 - current;
    if (mFlowMarks.empty())
        mFlowMarks.Resize(mTerrain->mDepth * mTerrain->mWidth);
    SC4Rect<int32_t> *area = &mRegion->mBounds;
    for (int x = area->left; x <= area->right; x++)
    {
        for (int z = area->top; z <= area->bottom; z++)
        {
            cWaterCell_0073EF00 &cell = mCells[mTerrain->GetVertIndex(x, z)];
            float source = cell.source;
            if (source > 0.0f)
                cell.depth[next] = source;
            // the original compares the old depth with 0 here and does the same in both cases
            else if (cell.depth[current] > 0.0f)
                cell.depth[next] = 0.0f;
            else
                cell.depth[next] = 0.0f;
        }
    }
    for (int x = area->left; x <= area->right; x++)
    {
        for (int z = area->top; z <= area->bottom; z++)
        {
            int index = mTerrain->GetVertIndex(x, z);
            cWaterCell_0073EF00 &cell = mCells[index];
            float source = cell.source;
            float depth = mCells[index].depth[current];
            float level = depth + mTerrain->mVertices[index].height;
            float &sediment = cell.sediment;
            if (depth > 0.0f)
            {
                uint8_t mask = mTerrain->GetNeighborFlags(x, z);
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
                    if (mTerrain->IsInside(targetX, targetZ))
                    {
                        float mark = (1.0f - depth / total) * depth;
                        float &oldMark = mFlowMarks[mTerrain->mWidth * targetZ + targetX];
                        if (mark > oldMark)
                        {
                            oldMark = mark;
                            bool diagonal = flow_0073EF00.z * flow_0073EF00.x < 0.0f;   // has its own stack slot
                            mTerrain->FlipInternalTriangulation(targetX, targetZ, diagonal);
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
                    int neighbor = mTerrain->mNeighborOffsets[0] + index;
                    if (drops[0] > 0.0f)
                    {
                        float &neighborDepth = mCells[neighbor].depth[next];
                        float &neighborSediment = mCells[neighbor].sediment;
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
                MoveWater_0073EF00(open1, 1, index, next, drops[1], waterShare, sedimentShare, sediment);
                MoveWater_0073EF00(open2, 2, index, next, drops[2], waterShare, sedimentShare, sediment);
                MoveWater_0073EF00(open3, 3, index, next, drops[3], waterShare, sedimentShare, sediment);
                MoveWater_0073EF00(open4, 4, index, next, drops[4], waterShare, sedimentShare, sediment);
                MoveWater_0073EF00(open5, 5, index, next, drops[5], waterShare, sedimentShare, sediment);
                MoveWater_0073EF00(open6, 6, index, next, drops[6], waterShare, sedimentShare, sediment);
                MoveWater_0073EF00(open7, 7, index, next, drops[7], waterShare, sedimentShare, sediment);
                mCells[index].depth[next] += waterShare * depth;
                if (sediment > 0.0f && cell.IsSlow())
                {
                    float deposit = std::min(sediment, kMaxSedimentToDeposit);
                    mTerrain->mVertices[index].height += deposit;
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
            int index = mTerrain->GetVertIndex(x, z);
            float height = mTerrain->mVertices[index].height;
            float &depth = mCells[index].depth[next];
            float source = mCells[index].source;
            if (source > 0.0f)
            {
                if (source > depth)
                    depth = source;
            }
            else if (depth < 0.001f)
                depth = 0.0f;
            if (height < mTerrain->mSeaLevel)
                depth = mTerrain->mSeaLevel - height;
        }
    }
    mCurrent = next;
    if (next == 0)
    {
        for (int x = area->left; x <= area->right; x++)
        {
            for (int z = area->top; z <= area->bottom; z++)
            {
                cWaterCell_0073EF00 &cell = mCells[mTerrain->GetVertIndex(x, z)];
                float meanDepth = (cell.depth[1] + cell.depth[0]) * 0.5f;
                if (meanDepth < 0.01f)
                    meanDepth = 0.0f;
                else if (meanDepth < 1.0f)
                    meanDepth = 1.0f;
                cell.meanDepth = meanDepth;
            }
        }
    }
}
#pragma code_seg()
