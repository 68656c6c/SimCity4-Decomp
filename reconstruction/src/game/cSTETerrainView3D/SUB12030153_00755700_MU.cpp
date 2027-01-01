#include <algorithm>
#include "cRZRect.h"
#include "SC4DrawContext.h"
#include "cSTETerrainView3D.h"
extern long DAT_00b4c750, DAT_00b4c74c_00755700;
extern const unsigned short *DAT_00b4c6fc;
extern int DAT_00b4c700_00755700;
extern char *DAT_00b4c75c_00755700;
extern char *DAT_00b4c6bc_00755700;
extern long *DAT_00b4c6c8, *DAT_00b4c6c4_00755700;
#pragma code_seg(".text$00755700")
bool cSTETerrainView3D::DrawWaterSurfaceSubsetInViewFrustum(cRZRect cells, SC4DrawContext *context)
{
    int y0 = std::max<int>(0, cells.top);
    int y1 = std::min<int>(DAT_00b4c750, cells.bottom);
    cells.left = std::max<int>(0, cells.left);
    cells.right = std::min<int>(DAT_00b4c74c_00755700, cells.right);
    int firstRow = firstWaterViewRow;
    int top = std::max<int>(y0, firstRow);
    int endRow = endWaterViewRow;
    int bot = std::min<int>(y1, endRow);
    if (top >= bot)
        return true;
    context->SetIndexBuffer(DAT_00b4c700_00755700, DAT_00b4c6fc);
    for (int row = top; row < bot - 1; row++)
    {
        if (DAT_00b4c6bc_00755700[row] || DAT_00b4c6bc_00755700[row + 1])
        {
            int lx = cells.left;
            int rx = cells.right;
            lx = std::max<int>(lx, DAT_00b4c6c8[row]);
            rx = std::min<int>(rx, DAT_00b4c6c4_00755700[row]);
            int n = (rx - lx) * 2 - 2;
            if (n > 0)
            {
                context->SetVertexBuffer(0xb, DAT_00b4c74c_00755700, DAT_00b4c75c_00755700 + DAT_00b4c74c_00755700 * row * 0x20);
                context->DrawPrimsIndexed(0, lx * 6, n * 3);
            }
        }
    }
    return true;
}
#pragma code_seg()
