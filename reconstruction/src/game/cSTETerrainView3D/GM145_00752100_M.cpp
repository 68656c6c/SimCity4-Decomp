#include "SC4DrawContext.h"
#include "cSTETerrainVertex.h"
#include "cSTETerrainView3D.h"

extern char *DAT_00b4c6d0;                              // for each row of vertices: whether its terrain can be seen
extern int DAT_00b4c74c;                                // vertices of a row
extern cSTESurfaceVertex *DAT_00b4c758;
extern int DAT_00b4c700;                                // indices of a row
extern unsigned short *DAT_00b4c6f4;                    // indices, a block for each row
extern int *DAT_00b4c6d8;                               // first column to draw of each row
extern int *DAT_00b4c6d4;                               // end of the columns to draw of each row

#pragma code_seg(".text$00752100")
bool cSTETerrainView3D::DrawTextureLessTerrainSurface(SC4DrawContext *context)
{
    int row = firstTerrainDrawRow;
    if (row < lastTerrainDrawRow) {
        char *isRowVisible = DAT_00b4c6d0;
        do {
            if (isRowVisible[row] != 0 || isRowVisible[row + 1] != 0) {
                context->SetVertexBuffer(0xb, DAT_00b4c74c * 2, DAT_00b4c758 + DAT_00b4c74c * row);
                context->SetIndexBuffer(DAT_00b4c700, DAT_00b4c6f4 + DAT_00b4c700 * row);
                int first = DAT_00b4c6d8[row];
                context->DrawPrimsIndexed(0, first * 6, (DAT_00b4c6d4[row] - first - 1) * 6);
                isRowVisible = DAT_00b4c6d0;
            }
            row++;
        } while (row < lastTerrainDrawRow);
    }
    return true;
}
#pragma code_seg()
