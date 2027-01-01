// cSTEVolcanoLava_0075F4A0::DoLavaFlow (0075F4A0): adds new lava at the source, lets the lava of every vertex flow to its lowest
// neighbour and turns some of it into ground.
#include "cSTETerrain.h"

struct tTerrainVertex_0075F4A0
{
	float height;
	uint8_t pad_0x04[0x20];
};

extern float DAT_00b0d75c_0075F4A0;   // flow rate at and above the limit
extern float DAT_00b0d760_0075F4A0;   // height difference limit
extern float DAT_00b0d764_0075F4A0;   // ground made of one unit of lava
extern float DAT_00b0d778_0075F4A0;   // cooling factor under water
extern float DAT_00b0d788_0075F4A0;   // lava depth below which it only fades

inline bool IsEdgeVertex_0075F4A0(const cSTETerrain *terrain, uint32_t vertex)
{
	uint32_t z = vertex / terrain->vertexCountX;
	uint32_t x = vertex - terrain->vertexCountX * z;
	return x == 0 || x == terrain->cellCountX || z == 0 || z == terrain->cellCountZ;
}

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
	cSTETerrain *mTerrain;               // +0x14
	uint8_t pad_0x18[0x38 - 0x18];
	int mVertexCountX;                   // +0x38
	uint8_t pad_0x3c[0x48 - 0x3c];
	float *mLavaDepths;                  // +0x48, per vertex
	SC4Rect<int32_t> mSourceRect;             // +0x4c
	SC4Rect<int32_t> mLavaRect;               // +0x5c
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
	SC4Rect<int32_t> changed;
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
			if (IsEdgeVertex_0075F4A0(mTerrain, vertex))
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
					neighbour = mTerrain->neighborOffsets[direction] + vertex;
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
	mTerrain->PadRectangle(mLavaRect, 1);
	PrepareForDisplay_0075F4A0();
	if (changed.left <= changed.right && changed.top <= changed.bottom)
	{
		mTerrain->RedisplayTerrain(1, 1, changed, 3);
		if (++mChangeCount >= 100)
		{
			mTerrain->StopAccumulatingTextureUpdates();
			mChangeCount = 0;
		}
		mTerrain->StartAccumulatingTextureUpdates();
	}
}
#pragma code_seg()
