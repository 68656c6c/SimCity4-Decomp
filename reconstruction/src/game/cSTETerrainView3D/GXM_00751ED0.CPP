#include "cSTESelectedTerrainArea.h"
#include "cSTETerrainView3D.h"

#pragma code_seg(".text$00751ED0")
void cSTETerrainView3D::ClearCurrentSelections()
{
    if (selectedArea)
        selectedArea->ClearSelections();
}
#pragma code_seg()
