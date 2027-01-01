#include <algorithm>
#include <vector>

#include "gzcom.h"
#include "cS3DVector2.h"


extern float gUnsetVectorComponent_00726BF0;                             // 0x00B4B384, fill value of an unset vector component

struct cS3DVector3
{
	float x, y, z;
	cS3DVector3() : x(gUnsetVectorComponent_00726BF0), y(gUnsetVectorComponent_00726BF0), z(gUnsetVectorComponent_00726BF0) {}
	cS3DVector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	float Dot(const cS3DVector3 &v) const { return x * v.x + y * v.y + z * v.z; }
};

#include "cISTETerrain.h"
#include "SC4Rect.h"
#include "cRZMessage2Standard.h"
#include "cIGZMessageServer2.h"
extern cIGZMessageServer2 *gMessageServer_00726BF0;                // 0x00B43CCC

typedef std::vector<uint8_t> cMoistureRow_00726BF0;
typedef std::vector<cMoistureRow_00726BF0> cMoistureMap_00726BF0;

// rounds through the bits of a float: 1.5 * 2^23 leaves the integer in the mantissa
inline int RoundToInt(float value)
{
	value += 12582912.0f;
	return reinterpret_cast<int &>(value) - 0x4b400000;
}

#include "cISC4WeatherSimulator.h"

class cSC4WeatherSimulator : public cISC4WeatherSimulator   // TODO(layout): only the members used here
{
public:
	void SimulateMoisture(const SC4Rect<uint32_t> &area);

	char pad_0x04[0x24];
	cISTETerrain *terrain;                                // +0x28
	char pad_0x2c[0x20];
	uint32_t cellsPerTileX, cellsPerTileZ;                // +0x4c
	char pad_0x54[0x88];
	cMoistureMap_00726BF0 moisture;                                // +0xdc
	cMoistureMap_00726BF0 waterMoisture;                           // +0xe8
	float baseMoisture;                                   // +0xf4
	char pad_0xf8[0xc];
	float windEffect;                                     // +0x104
	float valleyMoisture;                                 // +0x108
	float valleyThreshold;                                // +0x10c
};

// weights 1 2 1; source has one value more than target at each end
inline void SmoothRow_00726BF0(float *target, const float *source, uint32_t count)
{
	if (count)
	{
		do
		{
			*target++ = (source[0] + source[2]) + source[1] * 2.0f;
			++source;
		} while (--count);
	}
}

// the same weights for one element, p[1] is the middle
// codegen-only: written p[1] + p[1] and apart from SmoothRow_00726BF0; one shared text or p[1] * 2.0f moves 4 to 10 more rows
inline float WeightedSum_00726BF0(const float *p)
{
	return (p[0] + p[2]) + (p[1] + p[1]);
}

#pragma code_seg(".text$00726BF0")
void cSC4WeatherSimulator::SimulateMoisture(const SC4Rect<uint32_t> &area)
{
	terrain->CellCountX();
	terrain->CellCountZ();
	uint32_t countX = moisture.size();
	uint32_t countZ = moisture[0].size();

	// the area itself, and with the borders the two smoothing steps need
	int left = std::max<int>(0, area.left);
	int top = std::max<int>(0, area.top);
	uint32_t right = std::min<int>(countX, area.right);
	uint32_t bottom = std::min<int>(countZ, area.bottom);
	int left2 = std::max<int>(0, left - 2);
	int top2 = std::max<int>(0, top - 2);
	uint32_t right2 = std::min<int>(countX, right + 2);
	uint32_t bottom2 = std::min<int>(countZ, bottom + 2);
	int left4 = std::max<int>(0, left - 4);
	int top4 = std::max<int>(0, top - 4);
	uint32_t right4 = std::min<int>(countX, right + 4);
	uint32_t bottom4 = std::min<int>(countZ, bottom + 4);

	uint32_t x, z;       // shared by all loops: with a variable per loop the stack slots differ
	int cellsPerTile = cellsPerTileX * cellsPerTileZ;
	float heightScale = 1.0f / cellsPerTile;
	uint32_t cellCount = countX * countZ;
	std::vector<float> heights(cellCount);
	std::vector<float> smoothed_00726BF0(cellCount);
	// signed char: the fill constructor called here, 0x00608EC0, has the bytes of the signed char one; all reads are unsigned
	std::vector<int8_t> tiles(cellCount);
	if (left4 > 0 || top4 > 0 || right4 < countX || bottom4 < countZ)
		std::fill(heights.begin(), heights.end(), 0.0f);

	if (cellsPerTile == 1)
	{
		for (x = left4; x < right4; ++x)
		{
			SC4Rect<int32_t> column(x, top4, x, bottom4 - 1);
			terrain->GetAltitudes(column, &heights[x * countZ + top4], 1, 1);
		}
		for (x = left2; x < right2; ++x)
		{
			int8_t *tileRow = &tiles[x * countZ];
			const cMoistureRow_00726BF0 &waterRow = waterMoisture[x];
			for (z = top2; z < bottom2; ++z)
			{
				uint8_t value = waterRow[z];
				if (terrain->CellHasWater(x, z))
					value = 255;
				tileRow[z] = value;
			}
		}
	}
	else
	{
		for (x = left4; x < right4; ++x)
		{
			cMoistureRow_00726BF0 &moistureRow = moisture[x];
			const cMoistureRow_00726BF0 &waterRow = waterMoisture[x];
			float *heightRow = &heights[x * countZ];
			for (z = top4; z < bottom4; ++z)
			{
				float heightSum = 0.0f;
				uint8_t value = waterRow[z];
				for (uint32_t i = 0; i < cellsPerTileX; ++i)
				{
					for (uint32_t j = 0; j < cellsPerTileZ; ++j)
					{
						uint32_t cellX = x * cellsPerTileX + i;
						uint32_t cellZ = z * cellsPerTileZ + j;
						heightSum += terrain->GetAltitudeAtVertex(cellX, cellZ);
						if (terrain->CellHasWater(cellX, cellZ))
							value = 255;
					}
				}
				heightRow[z] = heightSum;
				moistureRow[z] = value;
			}
		}
	}

	// heights smoothed_00726BF0 with 1 2 1, first along z, then along x
	{
		std::vector<float> line(std::max<int>(countX, countZ) + 2, 0.0f);
		std::fill(line.begin(), line.end(), 0.0f);        // the binary clears it twice
		float *values = line.begin();
		for (x = left4; x < right4; ++x)
		{
			float *smoothedRow = &smoothed_00726BF0[x * countZ];
			const float *heightRow = &heights[x * countZ];
			// element by element in the binary; std::copy (tested) becomes memmove
			float *lineHeight = &values[top4 + 1];
			const float *height = heightRow + top4;
			for (int count = heightRow + bottom4 - height; count > 0; --count)
				*lineHeight++ = *height++;
			std::reverse_copy(values + 1, values + 3, values);
			std::reverse_copy(values + countX - 1, values + countX, values + countX + 1);
			SmoothRow_00726BF0(smoothedRow, values, countZ);
		}
		float smoothScale = heightScale * 0.0625f;
		for (z = top4; z < bottom4; ++z)
		{
			for (x = left4; x < right4; ++x)
				values[x + 1] = smoothed_00726BF0[x * countZ + z];
			std::reverse_copy(values + 1, values + 3, values);
			std::reverse_copy(values + countX - 1, values + countX, values + countX + 1);
			for (x = left4; x < right4; ++x)
				smoothed_00726BF0[x * countZ + z] = WeightedSum_00726BF0(values + x) * smoothScale;
		}
	}

	int flatMoisture = RoundToInt(baseMoisture * 255.0f);
	// codegen-only: both arms of the test are the same and cl drops it; it only adds one integer constant (50; 45, 48, 54, 60, 62 and 63 do the same)
	// to the list that orders the reloads at 0x00727542. The binary shows no trace of it.
	int valley = std::max<int>(0, std::min<int>(RoundToInt(flatMoisture == 50 ? valleyMoisture * 255.0f : valleyMoisture * 255.0f) + flatMoisture, 255));
	cS3DVector2 wind;
	GetAmbientWind(wind);
	for (x = left2; x < right2; ++x)
	{
		int8_t *tileRow = &tiles[x * countZ];
		const float *before = &smoothed_00726BF0[(x > 0 ? x - 1 : x) * countZ];
		const float *center = &smoothed_00726BF0[x * countZ];
		const float *after = &smoothed_00726BF0[(x < countX - 1 ? x + 1 : x) * countZ];
		for (z = top2; z < bottom2; ++z)
		{
			if (tileRow[z] == -1)
				continue;
			uint32_t sum = 0;
			float previousX = before[z];
			float nextX = after[z];
			float previousZ = center[z > 0 ? z - 1 : z];
			float nextZ = center[z < countZ - 1 ? z + 1 : z];
			float smoothHeight = center[z];
			float height = heights[x * countZ + z];
			float twiceHeight = 2.0f * smoothHeight;
			float curveX = nextX + previousX - twiceHeight;
			float curveZ = previousZ + nextZ - twiceHeight;
			for (uint32_t i = 0; i < cellsPerTileX; ++i)
			{
				for (uint32_t j = 0; j < cellsPerTileZ; ++j)
				{
					uint32_t cellX = x * cellsPerTileX + i;
					uint32_t cellZ = z * cellsPerTileZ + j;
					if ((curveX < 0.0f || curveZ < 0.0f) && height > smoothHeight)
					{
						// on a ridge: dry or wet by how the slope faces the wind
						cS3DVector3 windVector_00726BF0(wind.x, 0.0f, wind.y);
						cS3DVector3 normal;
						terrain->GetVertexNormal(cellX, cellZ, normal);
						int value = RoundToInt(flatMoisture - normal.Dot(windVector_00726BF0) * windEffect);
						if (value & ~0xff)
							value = ~(value >> 31);
						sum += static_cast<uint8_t>(value);
					}
					else if (curveX + curveZ > valleyThreshold && curveX > 0.0f && curveZ > 0.0f)
						sum += valley;
					else
						sum += flatMoisture;
				}
			}
			int value = (sum + static_cast<uint32_t>(cellsPerTile) / 2) / static_cast<uint32_t>(cellsPerTile) + static_cast<uint8_t>(tileRow[z]);
			if (value > 255)
				value = 255;
			tileRow[z] = value;
		}
	}

	// moisture smoothed_00726BF0 with 1 4 6 4 1, first along z, then along x
	{
		std::vector<int8_t> line(std::max<int>(countZ, countX) + 4);
		int8_t *values = line.begin();
		for (x = left2; x < right2; ++x)
		{
			int8_t *tileRow = &tiles[x * countZ];
			int8_t *lineTile = values + top2 + 2;
			const int8_t *tile = tileRow + top2;
			for (int count = tileRow + bottom2 - tile; count > 0; --count)
				*lineTile++ = *tile++;
			std::reverse_copy(values + 2, values + 5, values);
			std::reverse_copy(values + countZ - 1, values + countZ + 1, values + countZ + 2);
			for (z = top; z < bottom; ++z)
				tileRow[z] = (static_cast<uint8_t>(values[z]) + static_cast<uint8_t>(values[z + 4]) + 4u * (static_cast<uint8_t>(values[z + 1]) + static_cast<uint8_t>(values[z + 3])) + 6u * static_cast<uint8_t>(values[z + 2]) + 8u) >> 4;
		}
		for (z = top; z < bottom; ++z)
		{
			for (x = left2; x < right2; ++x)
				values[x + 2] = tiles[x * countZ + z];
			std::reverse_copy(values + 2, values + 5, values);
			std::reverse_copy(values + countX - 1, values + countX + 1, values + countX + 2);
			for (x = left; x < right; ++x)
				moisture[x][z] = (static_cast<uint8_t>(values[x]) + static_cast<uint8_t>(values[x + 4]) + 4u * (static_cast<uint8_t>(values[x + 1]) + static_cast<uint8_t>(values[x + 3])) + 6u * static_cast<uint8_t>(values[x + 2]) + 8u) >> 4;
		}
	}

	cRZMessage2Standard *message = new cRZMessage2Standard;
	message->AddRef();
	message->SetType(0x9b6d58e);
	message->SetVoid1(this);
	message->SetIGZUnknown(static_cast<cISC4WeatherSimulator *>(this));
	gMessageServer_00726BF0->MessagePost(message, false);
	message->Release();
}
#pragma code_seg()
