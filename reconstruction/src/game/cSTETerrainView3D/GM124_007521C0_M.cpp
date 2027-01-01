#include "cSTETerrainView3D.h"

extern char *DAT_00b4c6d0;                              // for each row of vertices: whether its terrain can be seen
extern int *DAT_00b4c6d4;                               // end of the columns to draw of each row
extern int *DAT_00b4c6d8;                               // first column to draw of each row

#pragma code_seg(".text$007521C0")
bool cSTETerrainView3D::DrawTextureLessTerrainSurfaceWithVertBufExtension(cSTEVertBufExtn *vertexBuffer)
{
    vertexBuffer->CreateBuffer();
    for (int row = firstTerrainDrawRow; row < lastTerrainDrawRow; row++) {
        if (DAT_00b4c6d0[row] != 0 || DAT_00b4c6d0[row + 1] != 0) {
            int last = DAT_00b4c6d4[row] - 1;
            int first = DAT_00b4c6d8[row];
            if (last > first)
                vertexBuffer->DrawPrimsIndexedUsingVertBuf(row, first, last);
        }
    }
    vertexBuffer->FlushBuffer();
    return true;
}
#pragma code_seg()
