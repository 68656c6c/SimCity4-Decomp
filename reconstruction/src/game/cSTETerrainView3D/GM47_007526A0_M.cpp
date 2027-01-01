#include "cSTESelectedTerrainArea.h"
#include "cSTETerrainView3D.h"

#pragma code_seg(".text$007526A0")
bool cSTETerrainView3D::MarkSelected(const SC4Point<int32_t> &cell, int32_t color, bool clearPreviousSelections)
{
    if (selectedArea)
        return selectedArea->MarkSelected(cell, color, clearPreviousSelections);
    return false;
}
#pragma code_seg()
