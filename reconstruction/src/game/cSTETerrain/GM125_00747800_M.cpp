#include "cSTETerrain.h"
#pragma code_seg(".text$00747800")
bool cSTETerrain::Load(cIGZPersistDBSegment *x)
{
    bool r = LoadMiscTerrainData(x);
    if (r) {
        r = LoadAltitudes(x);
        if (r) r = LoadVertexProperties(x);
    }
    field_0x68 = r;
    return true;
}
#pragma code_seg()
