#include <algorithm>
#include "cRZRect.h"
#include "SC4DrawContext.h"
#include "cSTETerrainView3D.h"
extern long DAT_00b4c750, DAT_00b4c74c_00755560;
extern const unsigned short *DAT_00b4c6fc;
extern int DAT_00b4c700_00755560;
extern char *DAT_00b4c75c_00755560;
extern char *DAT_00b4c6cc_00755560;
extern long *DAT_00b4c6d8, *DAT_00b4c6d4_00755560;
#pragma code_seg(".text$00755560")
bool cSTETerrainView3D::DrawWaterSurfaceSubsetInDrawFrustum(cRZRect cells, SC4DrawContext *context)
{
    int y0 = std::max<int>(0, cells.top);
    int y1 = std::min<int>(DAT_00b4c750, cells.bottom);
    cells.left = std::max<int>(0, cells.left);
    cells.right = std::min<int>(DAT_00b4c74c_00755560, cells.right);
    int firstRow = firstWaterDrawRow;
    int top = std::max<int>(y0, firstRow);
    int endRow = endWaterDrawRow;
    int bot = std::min<int>(y1, endRow);
    if (top >= bot)
        return true;
    context->SetIndexBuffer(DAT_00b4c700_00755560, DAT_00b4c6fc);
    for (int row = top; row < bot - 1; row++)
    {
        if (DAT_00b4c6cc_00755560[row] || DAT_00b4c6cc_00755560[row + 1])
        {
            int lx = cells.left;
            int rx = cells.right;
            lx = std::max<int>(lx, DAT_00b4c6d8[row]);
            rx = std::min<int>(rx, DAT_00b4c6d4_00755560[row]);
            int n = (rx - lx) * 2 - 2;
            if (n > 0)
            {
                context->SetVertexBuffer(0xb, DAT_00b4c74c_00755560, DAT_00b4c75c_00755560 + DAT_00b4c74c_00755560 * row * 0x20);
                context->DrawPrimsIndexed(0, lx * 6, n * 3);
            }
        }
    }
    return true;
}
#pragma code_seg()
