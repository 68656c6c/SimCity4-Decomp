#include "cSTETerrainView3D.h"

extern int DAT_00b0d6fc;                                // type of the terrain
extern int DAT_00b4c70c;                                // zoom

#pragma code_seg(".text$007574A0")
void cSTETerrainView3D::ChangeTerrainType(int32_t terrainType)
{
    if (DAT_00b0d6fc != terrainType) {
        ReleaseLoadedTerrainTextures();
        int zoom = DAT_00b4c70c;
        DAT_00b0d6fc = terrainType;
        SetUpTexturesForCurrentTerrainTypeAndZoom(zoom);
    }
}
#pragma code_seg()
