#include "SC4DrawContext.h"
#include "SC4ViewUtilities.h"
#include "cSTETerrainView3D.h"
// Row culling of the terrain view: which cell rows show terrain and which show water.
template<class T> inline const T &Max(const T &a, const T &b) { return a < b ? b : a; }
template<class T> inline const T &Min(const T &a, const T &b) { return b < a ? b : a; }
#define SC4_ASSERT(c) typedef char sc4_assert_[(c) ? 1 : -1]
struct sTerrainVertex_00751FF0 { float x, height, z; char pad_0x0C[0x14]; };
SC4_ASSERT(sizeof(sTerrainVertex_00751FF0) == 0x20);
extern int *DAT_00b4c6c4;             // end column of each row
extern int *DAT_00b4c6c8;             // first column of each row
extern bool *DAT_00b4c6c0;            // row shows terrain
extern bool *DAT_00b4c6bc;            // row shows water
extern int DAT_00b4c74c;               // vertices per row
extern sTerrainVertex_00751FF0 *DAT_00b4c758;   // terrain
extern sTerrainVertex_00751FF0 *DAT_00b4c75c;   // water
extern float DAT_00ab4324;             // cell size
#pragma code_seg(".text$00751FF0")
void cSTETerrainView3D::ComputeMinimumVisibleHtAtViewRows(SC4DrawContext *context, float *heights)
{
    const SC4ViewUtilities *viewUtilities = context->viewUtilities;
    float planeX = viewUtilities->lowerPlane[0];
    float planeZ = viewUtilities->lowerPlane[2];
    float planeD = viewUtilities->lowerPlane[3];
    float scale = -1.0f / viewUtilities->lowerPlane[1];
    for (int row = firstViewRow; row < endViewRow; ++row)
    {
        heights[row] = 3.4028235e38f;
        int first = DAT_00b4c6c8[row];
        if (first < DAT_00b4c6c4[row])
        {
            float z = (float)row * DAT_00ab4324 * planeZ;
            float height = ((float)first * DAT_00ab4324 * planeX + z + planeD) * scale;
            heights[row] = height;
            int end = DAT_00b4c6c4[row];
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
#pragma code_seg(".text$007539D0")
void cSTETerrainView3D::ComputeHeightBasedCullingInfoForViewFrustum(SC4DrawContext *context)
{
    float minimumHeights[257];
    ComputeMinimumVisibleHtAtViewRows(context, minimumHeights);
    bool seen = false, seenTerrain = false, seenWater = false;
    int newFirstRow = endViewRow;
    int newLastRow = lastViewRow;
    firstTerrainViewRow = endViewRow;
    endTerrainViewRow = endViewRow;
    firstWaterViewRow = endViewRow;
    endWaterViewRow = endViewRow;
    for (int row = firstViewRow; row < endViewRow; ++row)
    {
        int endColumn = DAT_00b4c6c4[row];
        int firstColumn = DAT_00b4c6c8[row];
        if (firstColumn >= endColumn)
        {
            DAT_00b4c6c0[row] = false;
            DAT_00b4c6bc[row] = false;
        }
        else
        {
            int index = DAT_00b4c74c * row + firstColumn;
            float maxTerrain = -3.4028235e38f;
            float minTerrain = 3.4028235e38f;
            float maxWater = -3.4028235e38f;
            for (int column = DAT_00b4c6c8[row]; column < endColumn; ++column, ++index)
            {
                if (maxTerrain < DAT_00b4c758[index].height)
                    maxTerrain = DAT_00b4c758[index].height;
                if (DAT_00b4c758[index].height < minTerrain)
                    minTerrain = DAT_00b4c758[index].height;
                if (DAT_00b4c75c[index].height > maxWater)
                    maxWater = DAT_00b4c75c[index].height;
            }
            DAT_00b4c6c0[row] = maxTerrain >= minimumHeights[row];
            DAT_00b4c6bc[row] = maxWater >= minimumHeights[row] && maxWater > minTerrain;
            if (DAT_00b4c6c0[row] || DAT_00b4c6bc[row])
            {
                int previousRow = row - 1;
                if (!seen)
                {
                    seen = true;
                    newFirstRow = row > 0 ? previousRow : 0;
                }
                if (DAT_00b4c6c0[row])
                {
                    if (!seenTerrain)
                    {
                        seenTerrain = true;
                        firstTerrainViewRow = row > 0 ? previousRow : 0;
                    }
                    endTerrainViewRow = previousRow + 3;
                }
                if (DAT_00b4c6bc[row])
                {
                    if (!seenWater)
                    {
                        seenWater = true;
                        firstWaterViewRow = row > 0 ? previousRow : 0;
                    }
                    endWaterViewRow = previousRow + 3;
                }
                if (row < lastViewRow)
                    newLastRow = previousRow + 2;
            }
        }
    }
    firstViewRow = Max(newFirstRow, firstViewRow);
    lastViewRow = Min(newLastRow, lastViewRow);
    endViewRow = lastViewRow + 1;
    firstTerrainViewRow = Max(firstTerrainViewRow, firstViewRow);
    endTerrainViewRow = Min(endTerrainViewRow, endViewRow);
    firstWaterViewRow = Max(firstWaterViewRow, firstViewRow);
    endWaterViewRow = Min(endWaterViewRow, endViewRow);
    lastTerrainViewRow = endTerrainViewRow - 1;
    lastWaterViewRow = endWaterViewRow - 1;
}
#pragma code_seg()
