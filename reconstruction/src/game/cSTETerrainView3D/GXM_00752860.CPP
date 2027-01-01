#include "cSTETerrainView3D.h"

#pragma code_seg(".text$00752860")
bool cSTETerrainView3D::SetAutomaticCellCursorUpdateStatus(bool update)
{
    bool wasUpdated = isCellCursorUpdated;
    isCellCursorUpdated = update;
    return wasUpdated;
}
#pragma code_seg()
