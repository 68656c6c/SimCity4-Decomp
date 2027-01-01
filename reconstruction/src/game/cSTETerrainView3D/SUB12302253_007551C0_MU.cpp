#include "cSTETerrain.h"
#include "cS3DVector2.h"
#include "SC4DrawContext.h"
#include "SC4ViewUtilities.h"
#include "cSTETerrainView3D.h"
struct tColorVertex { float x, y, z; unsigned char b, g, r, a; };   // 16 bytes
extern unsigned short *gStripIndices;                // 0xB4C6FC
extern unsigned gIndicesPerStrip;                    // 0xB4C700
extern int gCellsPerStrip;                           // 0xB4C744
extern int gStripCount;                              // 0xB4C748
extern int gVerticesX;                               // 0xB4C74C
extern int gVerticesZ;                               // 0xB4C750
extern tColorVertex *gEdgeColorVertices[4];          // 0xB4C790
extern float gWorldToCell;                           // 0xB0D72C
bool IntersectLines(const cS3DVector2 &start, const cS3DVector2 &delta, const cS3DVector2 &otherStart, const cS3DVector2 &otherDelta, cS3DVector2 *point);   // 0x5D7420
inline int RoundDown(float value)
{
	float biased = (value - 0.5f) + 12582912.0f;
	int result = *reinterpret_cast<int *>(&biased) - 0x4b400000;
	if (value == (float)(result + 1))
		result = result + 1;
	return result;
}
inline int RoundUp(float value)
{
	float biased = (value + 0.5f) + 12582912.0f;
	int result = *reinterpret_cast<int *>(&biased) - 0x4b400000;
	if (value == (float)(result - 1))
		result = result - 1;
	return result;
}
// Position of a point along a map edge, in cells; odd edges run along z.
inline float ToCell(const cS3DVector2 &point, int edge)
{
	return gWorldToCell * point[edge & 1];
}
#pragma code_seg(".text$007551C0")
bool cSTETerrainView3D::DrawWaterBox(SC4DrawContext *context)
{
	float seaLevel = terrain->GetSeaLevel();
	if (terrain->MinHeight() > seaLevel)
		return true;
	SC4ViewUtilities *view = context->viewUtilities;
	context->EnableCullFaceFlag(false);
	context->EnableTextureStateFlag(false, 0);
	context->SetIndexBuffer(gIndicesPerStrip, gStripIndices);
	context->SetDepthFunc(1);
	int savedOffset = context->depthOffset;
	for (int edge = 0; edge < 4; ++edge)
	{
		if (edge == visibleEdges[0] || edge == visibleEdges[1])
			context->SetDepthOffset(-1);
		else
			context->SetDepthOffset(-5);
		cS3DVector2 start, delta;
		start.x = gEdgeColorVertices[edge][0].x;
		start.y = gEdgeColorVertices[edge][1].z;
		int cells = (edge & 1) ? gStripCount : gCellsPerStrip;
		delta.x = gEdgeColorVertices[edge][cells].x - gEdgeColorVertices[edge][0].x;
		delta.y = gEdgeColorVertices[edge][cells].z - gEdgeColorVertices[edge][0].z;
		cS3DVector2 left, right;
		IntersectLines(start, delta, view->leftEdgeStart, view->leftEdgeDelta, &left);
		IntersectLines(start, delta, view->rightEdgeStart, view->rightEdgeDelta, &right);
		int first, last;
		if (left[edge & 1] < right[edge & 1])
		{
			first = RoundDown(ToCell(left, edge));
			last = RoundUp(ToCell(right, edge));
		}
		else
		{
			first = RoundDown(ToCell(right, edge));
			last = RoundUp(ToCell(left, edge));
		}
		if (edge == 1 || edge == 2)
		{
			int oldFirst = first;
			first = cells - last;
			last = cells - oldFirst;
		}
		int vertices = (edge & 1) ? gVerticesZ : gVerticesX;
		int lastVertex = vertices - 1;
		if (first < 0)
			first = 0;
		else if (first > lastVertex)
			first = lastVertex;
		if (last > lastVertex)
			last = lastVertex;
		else if (last < 0)
			last = 0;
		context->SetVertexBuffer(1, gVerticesX * 2, gEdgeColorVertices[edge]);
		int runStart = -1;
		int i;
		for (i = first; i <= last; ++i)
		{
			if (gEdgeColorVertices[edge][i].y > gEdgeColorVertices[edge][vertices + i].y)
			{
				if (runStart < 0)
				{
					runStart = i - 1;
					if (runStart < 0)
						runStart = 0;
				}
			}
			else if (runStart >= 0)
			{
				int triangles = (i - runStart) * 2;
				if (triangles > 0)
					context->DrawPrimsIndexed(0, runStart * 6, triangles * 3);
				runStart = -1;
			}
		}
		if (runStart >= 0)
		{
			if (i > lastVertex)
				i = lastVertex;
			int triangles = (i - runStart) * 2;
			if (triangles > 0)
				context->DrawPrimsIndexed(0, runStart * 6, triangles * 3);
		}
	}
	context->SetDepthOffset(savedOffset);
	context->SetDepthFunc(3);
	context->EnableTextureStateFlag(true, 0);
	context->EnableCullFaceFlag(true);
	return true;
}
#pragma code_seg()
