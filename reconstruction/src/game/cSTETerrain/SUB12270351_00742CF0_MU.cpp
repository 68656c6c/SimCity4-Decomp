#include <math.h>
#pragma intrinsic(sqrt)
#include "cSTETerrain.h"

extern const float DAT_00b0d688_00742CF0;  // cells per metre, 1/16
extern const float DAT_00b0d684_00742CF0;  // 1.0f

// rounds down through the mantissa of a float
inline int FloorToInt_00742CF0(float value)
{
	float biased = (value - 0.5f) + 12582912.0f;
	return *(int *)&biased - 0x4B400000;
}

// bilinear blend of the four vertex normals around the point, normalized
#pragma code_seg(".text$00742CF0")
void cSTETerrain::GetLerpedNormal(float x, float z, cS3DVector3 &normal)
{
	if (!LocationIsInBounds(x, z))
		return;

	float gridX = DAT_00b0d688_00742CF0 * x;
	float gridZ = DAT_00b0d688_00742CF0 * z;
	unsigned int cellX = FloorToInt_00742CF0(gridX);
	if ((float)(int)(cellX + 1) == gridX)
		++cellX;
	unsigned int cellZ = FloorToInt_00742CF0(gridZ);
	if ((float)(int)(cellZ + 1) == gridZ)
		++cellZ;
	float fractionX = gridX - (float)cellX;
	float fractionZ = gridZ - (float)cellZ;

	unsigned int index = vertexCountX * cellZ + cellX;
	cS3DVector3 corners[4] =
	{
		vertices[index].normal,
		vertices[index + 1].normal,
		vertices[index + vertexCountX].normal,
		vertices[index + vertexCountX + 1].normal
	};
	cS3DVector3 topNormal = (corners[1] - corners[0]) * fractionX + corners[0];
	cS3DVector3 bottomNormal = (corners[3] - corners[2]) * fractionX + corners[2];
	cS3DVector3 result = (bottomNormal - topNormal) * fractionZ + topNormal;
	float scale = DAT_00b0d684_00742CF0 / result.Length();
	normal = result * scale;
}
#pragma code_seg()
