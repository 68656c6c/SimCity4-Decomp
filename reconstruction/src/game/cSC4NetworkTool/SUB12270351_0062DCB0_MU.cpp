// flags: /nologo /c /O2 /Ob2 /MD /Gd /GR /EHsc
#include <algorithm>
#include <math.h>
#include "cS3DVector3.h"
#include "cS3DVector2.h"
#include "cISC4NetworkOccupant.h"
#include "cSC4NetworkTool.h"

// Integrated from GM184_0062DB30_M.cpp; its body has to be visible here.
inline void cSC4NetworkTool::GetVertexPosition(uint32_t vertex, float *x, float *z) const
{
	*x = (float)(vertex % vertexCountX) * cellSize;
	*z = (float)(vertex / vertexCountX) * cellSize;
}

extern const uint32_t kBackTriangle2_0062DCB0[3];   // 0xaa8900: 2, 3, 1
extern const uint32_t kBackTriangle1_0062DCB0[3];   // 0xaa890c: 0, 2, 1
extern const uint32_t kFrontTriangle2_0062DCB0[3];  // 0xaa8918: 2, 1, 3
extern const uint32_t kFrontTriangle1_0062DCB0[3];  // 0xaa8924: 0, 1, 2

inline int Direction_0062DCB0(float from, float to)
{
	if (to == from)
		return 0;
	return to > from ? 1 : -1;
}

// Hangs a vertical strip of square texture tiles below the two upper corners.
#pragma code_seg(".text$0062DCB0")
static void AddSuspender_0062DCB0(cISC4NetworkOccupant *occupant, cS3DVector3 *vertices, cS3DVector2 *texCoords,
	float width, float y1, float height1, float y2, float height2, uint32_t topTexture, uint32_t texture)
{
	if (height1 < width && height2 < width)
	{
		float scale = 1.0f / width;
		texCoords[2].y = height1 * scale;
		texCoords[3].y = height2 * scale;
		vertices[0].y = y1 + height1;
		vertices[1].y = y2 + height2;
		vertices[2].y = vertices[0].y - height1;
		vertices[3].y = vertices[1].y - height2;
		occupant->AddPart(&vertices->x, &texCoords->x, kFrontTriangle1_0062DCB0, topTexture);
		occupant->AddPart(&vertices->x, &texCoords->x, kFrontTriangle2_0062DCB0, topTexture);
		occupant->AddPart(&vertices->x, &texCoords->x, kBackTriangle1_0062DCB0, topTexture);
		occupant->AddPart(&vertices->x, &texCoords->x, kBackTriangle2_0062DCB0, topTexture);
	}
	else
	{
		float step1 = std::min(width, std::min(height1, height2));
		float step2 = step1;   // the first strip takes the same step at both ends
		float scale = 1.0f / width;
		texCoords[3].y = texCoords[2].y = scale * step1;
		vertices[0].y = y1 + height1;
		vertices[1].y = y2 + height2;
		vertices[2].y = vertices[0].y - step1;
		vertices[3].y = vertices[1].y - step2;
		occupant->AddPart(&vertices->x, &texCoords->x, kFrontTriangle1_0062DCB0, topTexture);
		occupant->AddPart(&vertices->x, &texCoords->x, kFrontTriangle2_0062DCB0, topTexture);
		occupant->AddPart(&vertices->x, &texCoords->x, kBackTriangle1_0062DCB0, topTexture);
		occupant->AddPart(&vertices->x, &texCoords->x, kBackTriangle2_0062DCB0, topTexture);
		height1 -= step1;
		height2 -= step2;
		while (height1 > 0.0f || height2 > 0.0f)
		{
			step1 = std::min(width, height1);
			step2 = std::min(width, height2);
			texCoords[2].y = scale * step1;
			texCoords[3].y = scale * step2;
			vertices[0].y = y1 + height1;
			vertices[1].y = y2 + height2;
			vertices[2].y = vertices[0].y - step1;
			vertices[3].y = vertices[1].y - step2;
			occupant->AddPart(&vertices->x, &texCoords->x, kFrontTriangle1_0062DCB0, texture);
			occupant->AddPart(&vertices->x, &texCoords->x, kFrontTriangle2_0062DCB0, texture);
			occupant->AddPart(&vertices->x, &texCoords->x, kBackTriangle1_0062DCB0, texture);
			occupant->AddPart(&vertices->x, &texCoords->x, kBackTriangle2_0062DCB0, texture);
			height1 -= step1;
			height2 -= step2;
		}
	}
}

#pragma code_seg(".text$0062DF30")
void cSC4NetworkTool::AddSuspendedBridgeStructures(cISC4NetworkOccupant *occupant, const tBridgePiece &piece, cSC4NetworkCellInfo *cell, const cSC4NetworkBridgeTypeInfo &info)
{
	if (!piece.suspenderFlags)
		return;

	int corners[4];
	if ((piece.suspenderFlags & 3) == 1)
	{
		corners[0] = 0;
		corners[1] = 1;
		corners[2] = 2;
		corners[3] = 3;
	}
	else
	{
		corners[0] = 1;
		corners[1] = 2;
		corners[2] = 3;
		corners[3] = 0;
	}

	for (uint32_t side = 0; side < 2; ++side)
	{
		if ((side == 0 && (piece.suspenderFlags & 0x10)) || (side == 1 && (piece.suspenderFlags & 8)))
			continue;

		cS3DVector3 vertices[4];
		cS3DVector2 texCoords[4];
		if (piece.suspenderFlags & 4)
		{
			float x1, z1, x2, z2, innerX, innerZ;
			GetVertexPosition(cell->vertices[corners[side * 2]], &x1, &z1);
			GetVertexPosition(cell->vertices[corners[side * 2 + 1]], &x2, &z2);
			GetVertexPosition(cell->vertices[corners[(3 - side * 2) & 3]], &innerX, &innerZ);
			float directionX = (float)Direction_0062DCB0(x1, innerX);
			float directionZ = (float)Direction_0062DCB0(z1, innerZ);
			x1 += directionX * info.suspenderInset;
			z1 += directionZ * info.suspenderInset;
			x2 += directionX * info.suspenderInset;
			z2 += directionZ * info.suspenderInset;
			float width;
			if (info.suspenderWidth != 0.0f)
				width = info.suspenderWidth;
			else
				width = std::max(fabs(x1 - x2), fabs(z1 - z2));
			float y1 = piece.cornerHeights[corners[side * 2]] + info.suspenderBase;
			float y2 = piece.cornerHeights[corners[side * 2 + 1]] + info.suspenderBase;
			vertices[2].x = vertices[0].x = x1;
			vertices[2].z = vertices[0].z = z1;
			vertices[3].x = vertices[1].x = (x1 + x2) * 0.5f;
			vertices[3].z = vertices[1].z = (z1 + z2) * 0.5f;
			texCoords[0].x = 0.0f;
			texCoords[0].y = 0.0f;
			texCoords[1].x = 0.5f;
			texCoords[1].y = 0.0f;
			texCoords[2].x = 0.0f;
			texCoords[3].x = 0.5f;
			AddSuspender_0062DCB0(occupant, vertices, texCoords, width,
				y1, piece.suspenderHeights[corners[side * 2]] * piece.suspenderScale,
				(y1 + y2) * 0.5f, piece.suspenderScale, info.suspenderTopTexture, info.suspenderTexture);
			vertices[2].x = vertices[0].x = (x1 + x2) * 0.5f;
			vertices[2].z = vertices[0].z = (z1 + z2) * 0.5f;
			vertices[3].x = vertices[1].x = x2;
			vertices[3].z = vertices[1].z = z2;
			AddSuspender_0062DCB0(occupant, vertices, texCoords, width,
				(y1 + y2) * 0.5f, piece.suspenderScale,
				y2, piece.suspenderHeights[corners[side * 2 + 1]] * piece.suspenderScale,
				info.suspenderTopTexture, info.suspenderTexture);
		}
		else
		{
			float innerX, innerZ;
			GetVertexPosition(cell->vertices[corners[side * 2]], &vertices[0].x, &vertices[0].z);
			GetVertexPosition(cell->vertices[corners[side * 2 + 1]], &vertices[1].x, &vertices[1].z);
			GetVertexPosition(cell->vertices[corners[(3 - side * 2) & 3]], &innerX, &innerZ);
			float directionX = (float)Direction_0062DCB0(vertices[0].x, innerX);
			float directionZ = (float)Direction_0062DCB0(vertices[0].z, innerZ);
			vertices[0].x += directionX * info.suspenderInset;
			vertices[2].x = vertices[0].x;
			vertices[0].z += directionZ * info.suspenderInset;
			vertices[2].z = vertices[0].z;
			vertices[1].x += directionX * info.suspenderInset;
			vertices[3].x = vertices[1].x;
			vertices[1].z += directionZ * info.suspenderInset;
			vertices[3].z = vertices[1].z;
			float width;
			if (info.suspenderWidth != 0.0f)
				width = info.suspenderWidth;
			else
				width = std::max(fabs(vertices[0].x - vertices[1].x), fabs(vertices[0].z - vertices[1].z));
			float height1 = piece.suspenderHeights[corners[side * 2]] * piece.suspenderScale;
			float height2 = piece.suspenderHeights[corners[side * 2 + 1]] * piece.suspenderScale;
			texCoords[0].x = 0.0f;
			texCoords[0].y = 0.0f;
			texCoords[1].x = 1.0f;
			texCoords[1].y = 0.0f;
			texCoords[2].x = 0.0f;
			texCoords[3].x = 1.0f;
			AddSuspender_0062DCB0(occupant, vertices, texCoords, width,
				piece.cornerHeights[corners[side * 2]] + info.suspenderBase, height1,
				piece.cornerHeights[corners[side * 2 + 1]] + info.suspenderBase, height2,
				info.suspenderTopTexture, info.suspenderTexture);
		}
	}
}
#pragma code_seg()
