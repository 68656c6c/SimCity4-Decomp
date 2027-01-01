#include "cSTESelectedTerrainArea.h"
#include "cSTETerrainView3D.h"

#pragma code_seg(".text$00752660")
bool cSTETerrainView3D::MarkSelected(std::vector<SC4Point<int32_t> > &cells, int32_t color, bool clearPreviousSelections)
{
    if (selectedArea)
        return selectedArea->MarkSelected(cells, color, clearPreviousSelections);
    return false;
}
#pragma code_seg()
