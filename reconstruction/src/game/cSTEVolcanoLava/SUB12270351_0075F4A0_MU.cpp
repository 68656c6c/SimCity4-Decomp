// cSTEVolcanoLava_0075F4A0::DoLavaFlow (0075F4A0): adds new lava at the source, lets the lava of every vertex flow to its lowest
// neighbour and turns some of it into ground.
#include "gzcom.h"

struct tVertexRect_0075F4A0 { int left, top, right, bottom; };

struct tTerrainVertex_0075F4A0
{
	float height;
	uint8_t pad_0x04[0x20];
};

class cSTETerrain_0075F4A0
{
public:
	virtual void vfn_0x00_0075F4A0(); virtual void vfn_0x04_0075F4A0(); virtual void vfn_0x08_0075F4A0(); virtual void vfn_0x0c_0075F4A0();
	virtual void vfn_0x10_0075F4A0(); virtual void vfn_0x14_0075F4A0(); virtual void vfn_0x18_0075F4A0(); virtual void vfn_0x1c_0075F4A0();
	virtual void vfn_0x20_0075F4A0(); virtual void vfn_0x24_0075F4A0(); virtual void vfn_0x28_0075F4A0(); virtual void vfn_0x2c_0075F4A0();
	virtual void vfn_0x30_0075F4A0(); virtual void vfn_0x34_0075F4A0(); virtual void vfn_0x38_0075F4A0(); virtual void vfn_0x3c_0075F4A0();
	virtual void vfn_0x40_0075F4A0(); virtual void vfn_0x44_0075F4A0(); virtual void vfn_0x48_0075F4A0(); virtual void vfn_0x4c_0075F4A0();
	virtual void vfn_0x50_0075F4A0(); virtual void vfn_0x54_0075F4A0(); virtual void vfn_0x58_0075F4A0(); virtual void vfn_0x5c_0075F4A0();
	virtual void vfn_0x60_0075F4A0(); virtual void vfn_0x64_0075F4A0(); virtual void vfn_0x68_0075F4A0(); virtual void vfn_0x6c_0075F4A0();
	virtual void vfn_0x70_0075F4A0(); virtual void vfn_0x74_0075F4A0(); virtual void vfn_0x78_0075F4A0(); virtual void vfn_0x7c_0075F4A0();
	virtual void vfn_0x80_0075F4A0(); virtual void vfn_0x84_0075F4A0(); virtual void vfn_0x88_0075F4A0(); virtual void vfn_0x8c_0075F4A0();
	virtual void vfn_0x90_0075F4A0(); virtual void vfn_0x94_0075F4A0(); virtual void vfn_0x98_0075F4A0(); virtual void vfn_0x9c_0075F4A0();
	virtual void vfn_0xa0_0075F4A0(); virtual void vfn_0xa4_0075F4A0(); virtual void vfn_0xa8_0075F4A0(); virtual void vfn_0xac_0075F4A0();
	virtual void vfn_0xb0_0075F4A0(); virtual void vfn_0xb4_0075F4A0(); virtual void vfn_0xb8_0075F4A0(); virtual void vfn_0xbc_0075F4A0();
	virtual void vfn_0xc0_0075F4A0(); virtual void vfn_0xc4_0075F4A0(); virtual void vfn_0xc8_0075F4A0(); virtual void vfn_0xcc_0075F4A0();
	virtual void vfn_0xd0_0075F4A0(); virtual void vfn_0xd4_0075F4A0(); virtual void vfn_0xd8_0075F4A0(); virtual void vfn_0xdc_0075F4A0();
	virtual void vfn_0xe0_0075F4A0(); virtual void vfn_0xe4_0075F4A0(); virtual void vfn_0xe8_0075F4A0(); virtual void vfn_0xec_0075F4A0();
	virtual void vfn_0xf0_0075F4A0(); virtual void vfn_0xf4_0075F4A0(); virtual void vfn_0xf8_0075F4A0(); virtual void vfn_0xfc_0075F4A0();
	virtual void vfn_0x100_0075F4A0(); virtual void vfn_0x104_0075F4A0(); virtual void vfn_0x108_0075F4A0(); virtual void vfn_0x10c_0075F4A0();
	virtual void RedisplayTerrain(int a, int b, const tVertexRect_0075F4A0 &rect, int flags);   // 0x110
	virtual void vfn_0x114_0075F4A0(); virtual void vfn_0x118_0075F4A0(); virtual void vfn_0x11c_0075F4A0(); virtual void vfn_0x120_0075F4A0();
	virtual void vfn_0x124_0075F4A0(); virtual void vfn_0x128_0075F4A0(); virtual void vfn_0x12c_0075F4A0(); virtual void vfn_0x130_0075F4A0();
	virtual void vfn_0x134_0075F4A0();
	virtual void vfn_0x138();   // 0x138
	virtual void vfn_0x13c();   // 0x13c

	bool IsWaterVertex(int vertex);                          // 0x00745950
	void RaiseVertex(int vertex, float amount);                    // 0x00744CA0
	void PadRectangle(tVertexRect_0075F4A0 *rect, int margin);   // 0x00741E30, stays inside the map
	// on the outer edge of the map
	bool IsEdgeVertex(uint32_t vertex) const
	{
		uint32_t z = vertex / mVertexCountX;
		uint32_t x = vertex - mVertexCountX * z;
		return x == 0 || x == mCellCountX || z == 0 || z == mCellCountZ;
	}

	uint8_t pad_0x04[0x28 - 4];
	uint32_t mCellCountX, mCellCountZ;   // +0x28
	uint8_t pad_0x30[8];
	uint32_t mVertexCountX;              // +0x38
	uint8_t pad_0x3c[0x84 - 0x3c];
	int mNeighbourOffsets[8];            // +0x84
};

extern float DAT_00b0d75c_0075F4A0;   // flow rate at and above the limit
extern float DAT_00b0d760_0075F4A0;   // height difference limit
extern float DAT_00b0d764_0075F4A0;   // ground made of one unit of lava
extern float DAT_00b0d778_0075F4A0;   // cooling factor under water
extern float DAT_00b0d788_0075F4A0;   // lava depth below which it only fades

// member names and offsets as in 0075E820
class cSTEVolcanoLava_0075F4A0
{
public:
	void DoLavaFlow(uint32_t elapsed);

private:
	int GetNeighborWithLowestLavaLevel_0075F4A0(int vertex);                                    // 0x0075DA90
	void SetThingsOnFire_0075F4A0(int vertex, float depth, float amount);         // 0x0075DE60
	void AddDecal_0075F4A0(int x, int z);                                     // 0x0075EDC0
	void PrepareForDisplay_0075F4A0();                                                 // 0x0075F090

	uint8_t pad_0x00[0x10];              // the vtables of the bases and the reference count
	bool mbInitialized;                  // +0x10
	cSTETerrain_0075F4A0 *mTerrain;               // +0x14
	uint8_t pad_0x18[0x38 - 0x18];
	int mVertexCountX;                   // +0x38
	uint8_t pad_0x3c[0x48 - 0x3c];
	float *mLavaDepths;                  // +0x48, per vertex
	tVertexRect_0075F4A0 mSourceRect;             // +0x4c
	tVertexRect_0075F4A0 mLavaRect;               // +0x5c
	uint8_t pad_0x6c[0x8c - 0x6c];
	tTerrainVertex_0075F4A0 *mTerrainVertices;    // +0x8c
	uint8_t pad_0x90[0x110 - 0x90];
	float mEmissionRate;                 // +0x110
	float mCoolingRate;                  // +0x114
	uint8_t pad_0x118[0x174 - 0x118];
	int mChangeCount;                    // +0x174
};

#pragma code_seg(".text$0075F4A0")
void cSTEVolcanoLava_0075F4A0::DoLavaFlow(uint32_t elapsed)
{
	float time = (float)elapsed;
	float emission = time * mEmissionRate;
	tVertexRect_0075F4A0 changed;
	changed.left = 0x7fffffff;
	changed.top = 0x7fffffff;
	changed.right = 0x80000000;
	changed.bottom = 0x80000000;
	float edgeRate = time * 1e-07f;
	bool cooling = true;
	float landRate = time * mCoolingRate;
	float waterRate = DAT_00b0d778_0075F4A0 * landRate;
	if (!(landRate > 0.0f))
		cooling = false;
	if (!mbInitialized)
		return;
	if (landRate > 1.0f)
		landRate = 1.0f;
	if (waterRate > 1.0f)
		waterRate = 1.0f;

	for (int z = mSourceRect.top; z <= mSourceRect.bottom; z++)
	{
		int x = mSourceRect.left;
		int vertex = mVertexCountX * z + x;
		for (; x <= mSourceRect.right; x++, vertex++)
		{
			mLavaDepths[vertex] += emission;
			if (x < mLavaRect.left)
				mLavaRect.left = x;
			if (x > mLavaRect.right)
				mLavaRect.right = x;
			if (z < mLavaRect.top)
				mLavaRect.top = z;
			if (z > mLavaRect.bottom)
				mLavaRect.bottom = z;
		}
	}

	for (int z = mLavaRect.top; z <= mLavaRect.bottom; z++)
	{
		int vertex = mVertexCountX * z + mLavaRect.left;
		for (int x = mLavaRect.left; x <= mLavaRect.right; x++, vertex++)
		{
			if (mLavaDepths[vertex] <= 0.0f)
				continue;
			int neighbour;
			float amount = 0.0f;   // stays 0 without a lower neighbour; the original jumps straight to the cooling then
			if (mTerrain->IsEdgeVertex(vertex))
			{
				// flows off the map
				neighbour = -1;
				amount = edgeRate * mLavaDepths[vertex];
			}
			else
			{
				int direction = GetNeighborWithLowestLavaLevel_0075F4A0(vertex);
				if (direction >= 0)
				{
					neighbour = mTerrain->mNeighbourOffsets[direction] + vertex;
					float drop = ((mTerrainVertices[vertex].height + mLavaDepths[vertex])
						- (mTerrainVertices[neighbour].height + mLavaDepths[neighbour])) * 0.5f;
					float rate;
					if (drop >= DAT_00b0d760_0075F4A0)
						rate = DAT_00b0d75c_0075F4A0;
					else
						rate = DAT_00b0d75c_0075F4A0 / DAT_00b0d760_0075F4A0 * drop;
					float available = drop > mLavaDepths[vertex] ? mLavaDepths[vertex] : drop;
					amount = rate * (time * available);
					if (amount > available)
						amount = available;
				}
			}
			if (amount > 0.0f)
			{
				if (neighbour >= 0)
				{
					SetThingsOnFire_0075F4A0(neighbour, mLavaDepths[neighbour], amount);
					mLavaDepths[neighbour] += amount;
				}
				mLavaDepths[vertex] -= amount;
			}
			if (cooling)
			{
				if (mLavaDepths[vertex] < DAT_00b0d788_0075F4A0)
				{
					if (mLavaDepths[vertex] < 0.1f)
						mLavaDepths[vertex] = 0.0f;
					else
						mLavaDepths[vertex] *= 0.9f;
				}
				else
				{
					float cooled;
					if (mTerrain->IsWaterVertex(vertex))
						cooled = waterRate * mLavaDepths[vertex];
					else
						cooled = landRate * mLavaDepths[vertex];
					mLavaDepths[vertex] -= cooled;
					AddDecal_0075F4A0(x, z);
					mTerrain->RaiseVertex(vertex, DAT_00b0d764_0075F4A0 * cooled);
					if (x < changed.left)
						changed.left = x;
					if (x > changed.right)
						changed.right = x;
					if (z < changed.top)
						changed.top = z;
					if (z > changed.bottom)
						changed.bottom = z;
				}
			}
		}
	}
	mTerrain->PadRectangle(&mLavaRect, 1);
	PrepareForDisplay_0075F4A0();
	if (changed.left <= changed.right && changed.top <= changed.bottom)
	{
		mTerrain->RedisplayTerrain(1, 1, changed, 3);
		if (++mChangeCount >= 100)
		{
			mTerrain->vfn_0x13c();
			mChangeCount = 0;
		}
		mTerrain->vfn_0x138();
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
