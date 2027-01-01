#include "SC4DrawContext.h"
#include "cSTETerrain.h"
#include "cSTETerrainView3D.h"

extern unsigned *DAT_00b4c6d8;                          // first column to draw of each row
extern unsigned *DAT_00b4c6d4;                          // end of the columns to draw of each row
extern char *DAT_00b4c6d0;                              // for each row of vertices: whether its terrain can be seen
extern int DAT_00b4c74c;                                // vertices of a row
extern cSTESurfaceVertex *DAT_00b4c758;
extern unsigned short *DAT_00b4c6f8;                    // indices of a row of cells, all split along the other diagonal
extern unsigned short *DAT_00b4c6fc;                    // indices of a row of cells
extern int DAT_00b4c700;                                // indices of a row

#pragma code_seg(".text$00752870")
void cSTETerrainView3D::DrawTerrainQuad(SC4DrawContext *context, uint32_t x, uint32_t z)
{
    if (z < firstTerrainDrawRow)
    {
        return;
    }
    if (z >= endTerrainDrawRow)
    {
        return;
    }
    if (x < DAT_00b4c6d8[z])
    {
        return;
    }
    if (x >= DAT_00b4c6d4[z])
    {
        return;
    }
    if (DAT_00b4c6d0[z] == 0 && DAT_00b4c6d0[z + 1] == 0)
    {
        return;
    }
    int firstOfRow = DAT_00b4c74c * z;
    context->SetVertexBuffer(0xb, DAT_00b4c74c, DAT_00b4c758 + firstOfRow);
    if (terrain->vertices[firstOfRow + x].flags & 0x3000)
    {
        context->SetIndexBuffer(DAT_00b4c700, DAT_00b4c6f8);
    }
    else
    {
        context->SetIndexBuffer(DAT_00b4c700, DAT_00b4c6fc);
    }
    context->DrawPrimsIndexed(0, x * 6, 6);
}
#pragma code_seg()
