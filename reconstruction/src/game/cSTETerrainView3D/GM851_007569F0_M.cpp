#include "cSTETerrain.h"
#include "cSTETerrainView3D.h"

extern int DAT_00b4c74c;                       // vertices of a row
extern int DAT_00b4c748;                       // cells along z
extern int DAT_00b4c744;                       // cells along x
extern cSTESurfaceVertex *DAT_00b4c758;

#pragma code_seg(".text$007569F0")
void cSTETerrainView3D::ObtainHeightFieldInfo(const SC4Rect<int32_t> &area)
{
    cSTETerrain *heightField = terrain;
    cSTETerrainVertex *vertices = heightField->vertices;
    float seaLevel = heightField->GetSeaLevel();
    for (int z = area.top; z <= area.bottom; z++) {
        int x = area.left;
        int index = DAT_00b4c74c * z + x;
        for (; x <= area.right; x++, index++) {
            cSTETerrainVertex *vertex = &vertices[index];
            DAT_00b4c758[index].y = vertex->height;
            if (z == DAT_00b4c748) UpdateBorderHeight(0, x, vertex->height, seaLevel);
            if (x == DAT_00b4c744) UpdateBorderHeight(1, DAT_00b4c748 - z, vertex->height, seaLevel);
            if (z == 0) UpdateBorderHeight(2, DAT_00b4c744 - x, vertex->height, seaLevel);
            if (x == 0) UpdateBorderHeight(3, z, vertex->height, seaLevel);
        }
    }
}
#pragma code_seg()
