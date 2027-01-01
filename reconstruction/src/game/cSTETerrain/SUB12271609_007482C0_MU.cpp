// cSTETerrain::DecideSurfaceCover: chooses the land texture of every vertex of a rectangle (flagged, covered by water, beach,
// or by height and moisture) and spreads it over the vertices around it.
#include <hash_map>
#include <math.h>
#include "cSC4ResponseCurve.h"
#pragma intrinsic(sqrt)
#include "cISC4WeatherSimulator.h"
#include "cSTETerrain.h"
#include "cSTESurfaceWater.h"

struct tSurfaceCoverInfo_00742F60                                       // how one land texture spreads, per zoom level
{
	float strength;
	cSC4ResponseCurve falloff[5];
	int cellRadius[5];
	float radius[5];
};
struct tTextureFamily_00742F60 { int id; uint32_t memberCount; };

extern float gBeachHeight_00742F60;                              // 0xB0D590
extern float gSnowHeight_00742F60;                               // 0xB0D5DC
extern float gHeightRangeScale_00742F60;                         // 0xB4B400
extern float gMaxCoveredDepth_00742F60;                          // 0xB0D5D8
extern float gDeepWaterDepth_00742F60;                           // 0xB0D5D4
extern uint8_t gMaxBeachSlope_00742F60;                          // 0xB0D58C, a distance from the water (see 0x007440C0)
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

#pragma code_seg(".text$00742F60")
// two of the three uses below have it expanded
uint32_t cSTETerrain::GetTextureFamilyMember(uint32_t cell, uint32_t texture)
{
	uint32_t row = cell / vertexCountX;
	uint32_t column = cell % vertexCountX;
	uint32_t index = row / gPatternCellSize_00742F60[zoom] * gPatternWidth_00742F60[zoom] + column / gPatternCellSize_00742F60[zoom];
	return gPattern_00742F60[zoom][index] % gTextureFamilies_00742F60[zoom][texture]->memberCount;
}
#pragma code_seg()

#pragma code_seg(".text$007482C0")
void cSTETerrain::DecideSurfaceCover(const SC4Rect<int32_t> &area)
{
	float beachTop = gBeachHeight_00742F60 + seaLevel;
	uint32_t flaggedTexture = gFlaggedTexture_00742F60[terrainType];
	float heightRange = (gSnowHeight_00742F60 - beachTop) * gHeightRangeScale_00742F60;
	SC4Rect<int32_t> padded = area;
	SC4Rect<int32_t> original = area;
	uint32_t (*heightTextures)[16] = gHeightTextures[terrainType];
	cSTETerrainView3D_00742F60::ChangeTerrainType(terrainType);
	cSTETerrainView3D_00742F60::SetUpTexturesForCurrentTerrainTypeAndZoom(zoom);
	PadRectangle(padded, gBorderCells_00742F60[zoom]);

	for (int z = padded.top; z <= padded.bottom; ++z)
	{
		uint32_t cell = vertexCountX * z + padded.left;
		float worldZ = z * 16.0f;
		for (int x = padded.left; x <= padded.right; ++x, ++cell)
		{
			if (surfaceWater->vertices[cell].depth > gMaxCoveredDepth_00742F60)
				continue;
			if (vertices[cell].flags & 8)
			{
				AddLandTypeAtVertex(cell, flaggedTexture, 50.0f);
				continue;
			}

			bool underWater = false;
			bool onLand = false;
			uint32_t texture;
			uint32_t landType;
			if (surfaceWater->vertices[cell].depth > 0.0f)
			{
				texture = surfaceWater->vertices[cell].depth >= gDeepWaterDepth_00742F60 ? 0x13 : 0x14;
				underWater = true;
				landType = (GetTextureFamilyMember(cell, texture) << 12) + texture;
			}
			else if (waterProximity[z][x] <= gMaxBeachSlope_00742F60 && vertices[cell].height <= beachTop)
			{
				texture = gBeachTexture_00742F60[terrainType];
				landType = (GetTextureFamilyMember(cell, texture) << 12) + texture;
				if (x >= original.left && z >= original.top && x <= original.right && z <= original.bottom)
					AddLandTypeAtVertex(cell, landType, 1.0f);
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
			SC4Rect<int32_t> reach;
			reach.left = x - cellRadius;
			if (reach.left < 0)
				reach.left = 0;
			reach.right = x + cellRadius;
			if (static_cast<uint32_t>(reach.right) > cellCountX)
				reach.right = cellCountX;
			reach.top = z - cellRadius;
			if (reach.top < 0)
				reach.top = 0;
			reach.bottom = z + cellRadius;
			if (static_cast<uint32_t>(reach.bottom) > cellCountZ)
				reach.bottom = cellCountZ;

			SC4Rect<int32_t> target;
			if (!target.Intersect(reach, original))
				continue;
			for (int targetZ = target.top; targetZ <= target.bottom; ++targetZ)
			{
				uint32_t targetCell = vertexCountX * targetZ + target.left;
				for (int targetX = target.left; targetX <= target.right; ++targetX, ++targetCell)
				{
					if (onLand && surfaceWater->vertices[targetCell].depth > 0.0f)
						continue;
					if (underWater && surfaceWater->vertices[targetCell].depth <= 0.0f)
						continue;
					if (vertices[targetCell].height <= beachTop && waterProximity[targetZ][targetX] <= gMaxBeachSlope_00742F60
						&& surfaceWater->vertices[targetCell].depth <= 0.0f)
						continue;
					int deltaZ = targetZ - z;
					int deltaX = targetX - x;
					double distance2 = deltaZ * deltaZ + deltaX * deltaX;
					if (distance2 < radius2)
					{
						float amount = brush->second.falloff[zoom].GetOutputValue(sqrt(distance2) * 16.0) * brush->second.strength;
						if (amount > 0.0f)
							AddLandTypeAtVertex(targetCell, landType, amount);
					}
				}
			}
		}
	}
}
#pragma code_seg()
