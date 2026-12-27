// cSTETerrain_00742F60::DecideSurfaceCover: chooses the land texture of every vertex of a rectangle (flagged, covered by water, beach,
// or by height and moisture) and spreads it over the vertices around it.
#include <vector>
#include <hash_map>
#include <math.h>
#pragma intrinsic(sqrt)

typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct cSC4CellRect_00742F60
{
	int left, top, right, bottom;
	bool Intersect(const cSC4CellRect_00742F60 &first, const cSC4CellRect_00742F60 &second);   // 0x48ED90
};
class cSC4ResponseCurve_00742F60
{
public:
	float GetOutputValue(float input);                  // 0x5F4250
private:
	char pad_0x00[0x10];
};
struct tSurfaceCoverInfo_00742F60                                       // how one land texture spreads, per zoom level
{
	float strength;
	cSC4ResponseCurve_00742F60 falloff[5];
	int cellRadius[5];
	float radius[5];
};
struct tTextureFamily_00742F60 { int id; uint32_t memberCount; };
struct tWaterCell_00742F60 { float depth; char pad_0x04[0x20]; };
struct tTerrainVertex_00742F60 { float height; char pad_0x04[0x1e]; uint8_t flags; char pad_0x23; };
class cSTESurfaceWater_00742F60 { public: char pad_0x00[0x18]; tWaterCell_00742F60 *cells; };   // +0x18

class cISC4WeatherSimulator_00742F60
{
public:
	virtual void vfn_0x00_00742F60();
	virtual void vfn_0x04_00742F60();
	virtual void vfn_0x08_00742F60();
	virtual void vfn_0x0c_00742F60();
	virtual void vfn_0x10_00742F60();
	virtual void vfn_0x14_00742F60();
	virtual void vfn_0x18_00742F60();
	virtual void vfn_0x1c_00742F60();
	virtual void vfn_0x20_00742F60();
	virtual void vfn_0x24_00742F60();
	virtual void vfn_0x28_00742F60();
	virtual void vfn_0x2c_00742F60();
	virtual void vfn_0x30_00742F60();
	virtual void vfn_0x34_00742F60();
	virtual void vfn_0x38_00742F60();
	virtual void vfn_0x3c_00742F60();
	virtual void vfn_0x40_00742F60();
	virtual uint32_t GetMoistureValue_00742F60(float x, float z);         // +0x44
	virtual void vfn_0x48_00742F60();
	virtual uint32_t GetMoistureType(float x, float z);          // +0x4c: the moisture value >> 4
};

extern float gBeachHeight_00742F60;                              // 0xB0D590
extern float gSnowHeight_00742F60;                               // 0xB0D5DC
extern float gHeightRangeScale_00742F60;                         // 0xB4B400
extern float gMaxCoveredDepth_00742F60;                          // 0xB0D5D8
extern float gDeepWaterDepth_00742F60;                           // 0xB0D5D4
extern uint8_t gMaxBeachSlope_00742F60;                          // 0xB0D58C
extern float gCellsPerMeter_007482C0_00742F60;                            // 0xB0D688
extern uint32_t gBeachTexture_00742F60[];                        // 0xB4B410
extern uint32_t gFlaggedTexture_00742F60[];                      // 0xB4B414
extern uint32_t gHeightTextures[][32][16];              // 0xB4B420: by terrain type, height level and moisture type
extern uint32_t gPatternWidth_00742F60[];                        // 0xB4BC20
extern uint32_t gBorderCells_00742F60[];                         // 0xB4BC48
extern std::vector<uint32_t> gPatternCellSize_00742F60;          // 0xB4BC90
extern std::vector<uint16_t> gPattern_00742F60[];                // 0xB4BC9C
extern std::hash_map<unsigned long, tSurfaceCoverInfo_00742F60> gSurfaceCovers_00742F60;   // by texture, 0xB4BCDC
extern tTextureFamily_00742F60 **gTextureFamilies_00742F60[];             // 0xB4C670

class cSTETerrainView3D_00742F60
{
public:
	static void ChangeTerrainType(int terrainType);                          // 0x7574A0
	static void SetUpTexturesForCurrentTerrainTypeAndZoom(int zoom);         // 0x7571D0
};

inline int FloorToInt_00742F60(float value)
{
	float biased = value - 0.5f + 12582912.0f;
	int whole = reinterpret_cast<int &>(biased) - 0x4b400000;
	if (static_cast<float>(whole + 1) == value)
		whole = whole + 1;
	return whole;
}

class cSTETerrain_00742F60
{
public:
	void AddLandTypeAtVertex_00742F60(uint32_t cell, uint32_t landType, float amount);   // 0x7405E0
	void PadRectangle_00742F60(cSC4CellRect_00742F60 *cells, int border);                        // 0x741E30
	uint32_t GetTextureFamilyMember(uint32_t cell, uint32_t texture);          // 0x742F60
	void DecideSurfaceCover(const cSC4CellRect_00742F60 &cells);

	char pad_0x00[0x18];
	int terrainType;                                    // +0x18
	char pad_0x1c[0x24 - 0x1c];
	cSTESurfaceWater_00742F60 *surfaceWater;                     // +0x24
	uint32_t width, depth;                              // +0x28
	char pad_0x30[0x38 - 0x30];
	uint32_t vertexCountX;                              // +0x38
	char pad_0x3c[0x6c - 0x3c];
	tTerrainVertex_00742F60 *vertices;                           // +0x6c
	char pad_0x70[0x7c - 0x70];
	float seaLevel;                                     // +0x7c
	char pad_0x80[0xbc - 0x80];
	int zoom;                                           // +0xbc
	char pad_0xc0[0x100 - 0xc0];
	cISC4WeatherSimulator_00742F60 *weather;                     // +0x100
	char pad_0x104[0x190 - 0x104];
	std::vector<std::vector<uint8_t> > slopes;          // +0x190
};

#pragma code_seg(".text$00742F60")
// two of the three uses below have it expanded
uint32_t cSTETerrain_00742F60::GetTextureFamilyMember(uint32_t cell, uint32_t texture)
{
	uint32_t row = cell / vertexCountX;
	uint32_t column = cell % vertexCountX;
	uint32_t index = row / gPatternCellSize_00742F60[zoom] * gPatternWidth_00742F60[zoom] + column / gPatternCellSize_00742F60[zoom];
	return gPattern_00742F60[zoom][index] % gTextureFamilies_00742F60[zoom][texture]->memberCount;
}
#pragma code_seg()

#pragma code_seg(".text$007482C0")
void cSTETerrain_00742F60::DecideSurfaceCover(const cSC4CellRect_00742F60 &cells)
{
	float beachTop = gBeachHeight_00742F60 + seaLevel;
	uint32_t flaggedTexture = gFlaggedTexture_00742F60[terrainType];
	float heightRange = (gSnowHeight_00742F60 - beachTop) * gHeightRangeScale_00742F60;
	cSC4CellRect_00742F60 padded = cells;
	cSC4CellRect_00742F60 original = cells;
	uint32_t (*heightTextures)[16] = gHeightTextures[terrainType];
	cSTETerrainView3D_00742F60::ChangeTerrainType(terrainType);
	cSTETerrainView3D_00742F60::SetUpTexturesForCurrentTerrainTypeAndZoom(zoom);
	PadRectangle_00742F60(&padded, gBorderCells_00742F60[zoom]);

	for (int z = padded.top; z <= padded.bottom; ++z)
	{
		uint32_t cell = vertexCountX * z + padded.left;
		float worldZ = z * 16.0f;
		for (int x = padded.left; x <= padded.right; ++x, ++cell)
		{
			if (surfaceWater->cells[cell].depth > gMaxCoveredDepth_00742F60)
				continue;
			if (vertices[cell].flags & 8)
			{
				AddLandTypeAtVertex_00742F60(cell, flaggedTexture, 50.0f);
				continue;
			}

			bool underWater = false;
			bool onLand = false;
			uint32_t texture;
			uint32_t landType;
			if (surfaceWater->cells[cell].depth > 0.0f)
			{
				texture = surfaceWater->cells[cell].depth >= gDeepWaterDepth_00742F60 ? 0x13 : 0x14;
				underWater = true;
				landType = (GetTextureFamilyMember(cell, texture) << 12) + texture;
			}
			else if (slopes[z][x] <= gMaxBeachSlope_00742F60 && vertices[cell].height <= beachTop)
			{
				texture = gBeachTexture_00742F60[terrainType];
				landType = (GetTextureFamilyMember(cell, texture) << 12) + texture;
				if (x >= original.left && z >= original.top && x <= original.right && z <= original.bottom)
					AddLandTypeAtVertex_00742F60(cell, landType, 1.0f);
			}
			else
			{
				float worldX = x * 16.0f;
				int level;
				if (vertices[cell].height <= beachTop)
					level = 31;
				else
				{
					level = 31 - FloorToInt_00742F60((vertices[cell].height - seaLevel) / heightRange * 30.0f);
					if (level < 0)
						level = 0;
					else if (level > 31)
						level = 31;
				}
				// A local for the call result, as in the integrated 0x547530 and 0x547630 (table[mVariation * 3 + model]): there too
				// the scaled index is the target of the add, and written into the index the call result is (add at 0x7485AF).
				uint32_t moistureType = weather->GetMoistureType(worldX, worldZ);
				texture = heightTextures[level][moistureType];
				onLand = true;
				landType = (GetTextureFamilyMember(cell, texture) << 12) + texture;
			}

			std::hash_map<unsigned long, tSurfaceCoverInfo_00742F60>::iterator brush = gSurfaceCovers_00742F60.find(texture);
			if (brush == gSurfaceCovers_00742F60.end())
				continue;

			float radius = gCellsPerMeter_007482C0_00742F60 * brush->second.radius[zoom];
			float radius2 = radius * radius;
			int cellRadius = brush->second.cellRadius[zoom];
			cSC4CellRect_00742F60 reach;
			reach.left = x - cellRadius;
			if (reach.left < 0)
				reach.left = 0;
			reach.right = x + cellRadius;
			if (static_cast<uint32_t>(reach.right) > width)
				reach.right = width;
			reach.top = z - cellRadius;
			if (reach.top < 0)
				reach.top = 0;
			reach.bottom = z + cellRadius;
			if (static_cast<uint32_t>(reach.bottom) > depth)
				reach.bottom = depth;

			cSC4CellRect_00742F60 target;
			if (!target.Intersect(reach, original))
				continue;
			for (int targetZ = target.top; targetZ <= target.bottom; ++targetZ)
			{
				uint32_t targetCell = vertexCountX * targetZ + target.left;
				for (int targetX = target.left; targetX <= target.right; ++targetX, ++targetCell)
				{
					if (onLand && surfaceWater->cells[targetCell].depth > 0.0f)
						continue;
					if (underWater && surfaceWater->cells[targetCell].depth <= 0.0f)
						continue;
					if (vertices[targetCell].height <= beachTop && slopes[targetZ][targetX] <= gMaxBeachSlope_00742F60
						&& surfaceWater->cells[targetCell].depth <= 0.0f)
						continue;
					int deltaZ = targetZ - z;
					int deltaX = targetX - x;
					double distance2 = deltaZ * deltaZ + deltaX * deltaX;
					if (distance2 < radius2)
					{
						float amount = brush->second.falloff[zoom].GetOutputValue(sqrt(distance2) * 16.0) * brush->second.strength;
						if (amount > 0.0f)
							AddLandTypeAtVertex_00742F60(targetCell, landType, amount);
					}
				}
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
