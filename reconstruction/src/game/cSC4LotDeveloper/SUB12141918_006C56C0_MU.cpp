#include "cISTETerrain.h"
#include "cSC4LotDeveloper.h"

__forceinline float SampleAltitude_006C56C0(const cSC4LotDeveloper *developer, float x, float z, bool includeWater)
{
	float altitude = developer->mTerrain->GetAltitude(x, z);
	if (includeWater)
	{
		float waterLevel = developer->mTerrain->GetWaterLevel(x, z);
		if (waterLevel > altitude)
			return waterLevel;
	}
	return altitude;
}

#define SAMPLE_EDGE_006C56C0(X, Z)                                           \
	{                                                               \
		float h = SampleAltitude_006C56C0(this, X, Z, includeWater);                 \
		if (lowest) { if (best > h) best = h; }                     \
		else if (best < h) best = h;                                \
	}

// one edge of the rectangle in 4 m steps; the step that would reach or pass
// the far end is replaced by the end itself
#define WALK_EDGE_006C56C0(FROM, TO, X, Z)                                   \
	{                                                               \
	float v = FROM;                                                 \
	if (v < TO) {                                                   \
		for (;;) {                                                  \
			SAMPLE_EDGE_006C56C0(X, Z)                                       \
			if (v < TO && v + 4.0f >= TO) {                         \
				v = TO;                                             \
				continue;                                           \
			}                                                       \
			v = v + 4.0f;                                           \
			if (!(v < TO))                                          \
				break;                                              \
		}                                                           \
	}}

#pragma code_seg(".text$006C56C0")
float cSC4LotDeveloper::GetLowestOrHighestAreaAltitude(const SC4Rect<float> &area, bool lowest, bool includeWater)
{
    SC4Rect<float> r = area;
    if (r.left < 0.0f)
        r.left = 0.0f;
    if (r.top < 0.0f)
        r.top = 0.0f;
    if (r.right >= mCitySizeX)
        r.right = mCitySizeX - 0.1f;
    if (r.bottom >= mCitySizeZ)
        r.bottom = mCitySizeZ - 0.1f;
    float best = 3.4028235e38f;
    if (!lowest)
        best = -3.4028235e38f;
    SC4Rect<int32_t> c;   // vertex indices on the 16 m grid
    c.left = (int)((r.left + 16.0f) * 0.0625f);
    c.top = (int)((r.top + 16.0f) * 0.0625f);
    c.right = (int)(r.right * 0.0625f);
    c.bottom = (int)(r.bottom * 0.0625f);
    if (c.right >= c.left && c.bottom >= c.top) {
        for (int x = c.left; x <= c.right; x++) {
            for (int z = c.top; z <= c.bottom; z++) {
                float h = GetTerrainAltitudeByVertex(x, z, includeWater);
                if (lowest) {
                    if (best > h)
                        best = h;
                } else if (best < h) {
                    best = h;
                }
            }
        }
    }
    WALK_EDGE_006C56C0(r.left, r.right, v, r.top)
    WALK_EDGE_006C56C0(r.top, r.bottom, r.right, v)
    WALK_EDGE_006C56C0(r.left, r.right, v, r.bottom)
    WALK_EDGE_006C56C0(r.top, r.bottom, r.left, v)
    return best;
}
#pragma code_seg()
