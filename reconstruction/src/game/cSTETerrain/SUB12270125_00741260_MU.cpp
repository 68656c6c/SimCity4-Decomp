#include "cSTETerrain.h"
// rounds down through the mantissa of a float
inline int FloorToInt_00741260(float value)
{
	float biased = (value - 0.5f) + 12582912.0f;
	return *(int *)&biased - 0x4B400000;
}

extern const float DAT_00b0d688_00741260;  // cells per metre, 1/16

#pragma code_seg(".text$00741260")
float cSTETerrain::GetAltitude(float x, float z)
{
	if (!LocationIsInBounds(x, z))
		return 0.0f;

	float gridX = DAT_00b0d688_00741260 * x;
	unsigned int cellX = FloorToInt_00741260(gridX);
	if ((float)(int)(cellX + 1) == gridX)
		++cellX;
	float gridZ = DAT_00b0d688_00741260 * z;
	unsigned int cellZ = FloorToInt_00741260(gridZ);
	if ((float)(int)(cellZ + 1) == gridZ)
		++cellZ;
	if (cellX > maxCellX)
		cellX = maxCellX;
	if (cellZ > maxCellZ)
		cellZ = maxCellZ;

	const cSTETerrainVertex *top = &vertices[vertexCountX * cellZ + cellX];
	float altitude = top->height;
	// position of the cell corner, held in locals as in 0x00745A40; the binary subtracts them only after both products (0x74136B)
	float cornerX = cellX * 16.0f;
	float cornerZ = cellZ * 16.0f;
	float dx = x - cornerX;
	float dz = z - cornerZ;
	const cSTETerrainVertex *bottom = &vertices[(cellZ + 1) * vertexCountX + cellX];
	float opposite = bottom[1].height;
	if (dx <= dz)
	{
		float corner = bottom[0].height;
		return ((opposite - corner) * dx + (corner - altitude) * dz) * DAT_00b0d688_00741260 + altitude;
	}
	float corner = top[1].height;
	return ((opposite - corner) * dz + (corner - altitude) * dx) * DAT_00b0d688_00741260 + altitude;
}
#pragma code_seg()
