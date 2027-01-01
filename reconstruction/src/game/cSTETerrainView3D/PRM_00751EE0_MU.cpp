#include "SC4DrawContext.h"
#include "SC4ViewUtilities.h"
#include "cSTETerrainView3D.h"
// Row culling of the terrain view: which cell rows show terrain and which show water.
template<class T> inline const T &Max(const T &a, const T &b) { return a < b ? b : a; }
template<class T> inline const T &Min(const T &a, const T &b) { return b < a ? b : a; }
#define SC4_ASSERT(c) typedef char sc4_assert_[(c) ? 1 : -1]
struct sTerrainVertex_00751EE0 { float x, height, z; char pad_0x0C[0x14]; };
SC4_ASSERT(sizeof(sTerrainVertex_00751EE0) == 0x20);
extern int *DAT_00b4c6d4;             // end column of each row
extern int *DAT_00b4c6d8;             // first column of each row
extern bool *DAT_00b4c6d0;            // row shows terrain
extern bool *DAT_00b4c6cc;            // row shows water
extern int DAT_00b4c74c;               // vertices per row
extern sTerrainVertex_00751EE0 *DAT_00b4c758;   // terrain
extern sTerrainVertex_00751EE0 *DAT_00b4c75c;   // water
extern float DAT_00ab4324;             // cell size
#pragma code_seg(".text$00751EE0")
void cSTETerrainView3D::ComputeMinimumVisibleHtAtDrawRows(SC4DrawContext *context, float *heights)
{
    const SC4ViewUtilities *viewUtilities = context->viewUtilities;
    float planeX = viewUtilities->drawLowerPlane[0];
    float planeZ = viewUtilities->drawLowerPlane[2];
    float planeD = viewUtilities->drawLowerPlane[3];
    float scale = -1.0f / viewUtilities->drawLowerPlane[1];
    for (int row = firstDrawRow; row < endDrawRow; ++row)
    {
        heights[row] = 3.4028235e38f;
        int first = DAT_00b4c6d8[row];
        if (first < DAT_00b4c6d4[row])
        {
            float z = (float)row * DAT_00ab4324 * planeZ;
            float height = ((float)first * DAT_00ab4324 * planeX + z + planeD) * scale;
            heights[row] = height;
            int end = DAT_00b4c6d4[row];
            if (end > 0)
            {
                float lastHeight = ((float)(end - 1) * DAT_00ab4324 * planeX + z + planeD) * scale;
                if (lastHeight < height)
                    heights[row] = lastHeight;
            }
        }
    }
}
#pragma code_seg()
#pragma code_seg(".text$007535A0")
void cSTETerrainView3D::ComputeHeightBasedCullingInfoForDrawFrustum(SC4DrawContext *context)
{
    float minimumHeights[257];
    ComputeMinimumVisibleHtAtDrawRows(context, minimumHeights);
    bool seen = false, seenTerrain = false, seenWater = false;
    int newFirstRow = endDrawRow;
    int newLastRow = lastDrawRow;
    firstTerrainDrawRow = endDrawRow;
    endTerrainDrawRow = endDrawRow;
    firstWaterDrawRow = endDrawRow;
    endWaterDrawRow = endDrawRow;
    for (int row = firstDrawRow; row < endDrawRow; ++row)
    {
        int endColumn = DAT_00b4c6d4[row];
        int firstColumn = DAT_00b4c6d8[row];
        if (firstColumn >= endColumn)
        {
            DAT_00b4c6d0[row] = false;
            DAT_00b4c6cc[row] = false;
        }
        else
        {
            int index = DAT_00b4c74c * row + firstColumn;
            float maxTerrain = -3.4028235e38f;
            float minTerrain = 3.4028235e38f;
            float maxWater = -3.4028235e38f;
            for (int column = DAT_00b4c6d8[row]; column < endColumn; ++column, ++index)
            {
                if (maxTerrain < DAT_00b4c758[index].height)
                    maxTerrain = DAT_00b4c758[index].height;
                if (DAT_00b4c758[index].height < minTerrain)
                    minTerrain = DAT_00b4c758[index].height;
                if (DAT_00b4c75c[index].height > maxWater)
                    maxWater = DAT_00b4c75c[index].height;
            }
            DAT_00b4c6d0[row] = maxTerrain >= minimumHeights[row];
            DAT_00b4c6cc[row] = maxWater >= minimumHeights[row] && maxWater > minTerrain;
            if (DAT_00b4c6d0[row] || DAT_00b4c6cc[row])
            {
                int previousRow = row - 1;
                if (!seen)
                {
                    seen = true;
                    newFirstRow = row > 0 ? previousRow : 0;
                }
                if (DAT_00b4c6d0[row])
                {
                    if (!seenTerrain)
                    {
                        seenTerrain = true;
                        firstTerrainDrawRow = row > 0 ? previousRow : 0;
                    }
                    endTerrainDrawRow = previousRow + 3;
                }
                if (DAT_00b4c6cc[row])
                {
                    if (!seenWater)
                    {
                        seenWater = true;
                        firstWaterDrawRow = row > 0 ? previousRow : 0;
                    }
                    endWaterDrawRow = previousRow + 3;
                }
                if (row < lastDrawRow)
                    newLastRow = previousRow + 2;
            }
        }
    }
    firstDrawRow = Max(newFirstRow, firstDrawRow);
    lastDrawRow = Min(newLastRow, lastDrawRow);
    endDrawRow = lastDrawRow + 1;
    firstTerrainDrawRow = Max(firstTerrainDrawRow, firstDrawRow);
    endTerrainDrawRow = Min(endTerrainDrawRow, endDrawRow);
    firstWaterDrawRow = Max(firstWaterDrawRow, firstDrawRow);
    endWaterDrawRow = Min(endWaterDrawRow, endDrawRow);
    lastTerrainDrawRow = endTerrainDrawRow - 1;
    lastWaterDrawRow = endWaterDrawRow - 1;
}
#pragma code_seg()
