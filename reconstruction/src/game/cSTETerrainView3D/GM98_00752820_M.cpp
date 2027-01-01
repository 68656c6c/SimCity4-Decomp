#include "cSTETerrainView3D.h"

extern int *DAT_00b4c6d8;                               // first column to draw of each row
extern int *DAT_00b4c6d4;                               // end of the columns to draw of each row

#pragma code_seg(".text$00752820")
void cSTETerrainView3D::GetDrawRows(int32_t *firstRow, int32_t *endRow, int32_t **firstColumns, int32_t **endColumns)
{
    *firstRow = firstDrawRow;
    *endRow = endDrawRow;
    *firstColumns = DAT_00b4c6d8;
    *endColumns = DAT_00b4c6d4;
}
#pragma code_seg()
