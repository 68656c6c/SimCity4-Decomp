#include "SC4DrawContext.h"
#include "cSTETerrain.h"
#include "cSTETerrainView3D.h"

extern unsigned short *DAT_00b4c6f4;                    // indices, a block for each row
extern cSTESurfaceVertex *DAT_00b4c758;
extern cSTESurfaceVertex *DAT_00b4c8b4;           // vertices that the vertex buffer draws
extern int DAT_00b4c74c;                                // vertices of a row

#pragma code_seg(".text$0075BD10")
bool cSTETerrainView3D::DrawTerrainSurface(SC4DrawContext *context, cSTEVertBufExtn *vertexBuffer)
{
    if (vertexBuffer) {
        DAT_00b4c8b4 = DAT_00b4c758;
        vertexBuffer->SetIndexBuffer(DAT_00b4c6f4, true);
    }
    cSTETerrainVertex *vertices = terrain->vertices;
    int z;
    for (z = firstTerrainDrawRow; z < endTerrainDrawRow; z++) {
        int index = firstDrawColumn + DAT_00b4c74c * z;
        int end = endDrawColumn + DAT_00b4c74c * z;
        for (; index < end; index++) {
            DAT_00b4c758[index].red = vertices[index].groundLight[0];
            DAT_00b4c758[index].green = vertices[index].groundLight[1];
            DAT_00b4c758[index].blue = vertices[index].groundLight[2];
        }
    }
    context->EnableTextureStateFlag(false, 0);
    if (vertexBuffer) DrawTextureLessTerrainSurfaceWithVertBufExtension(vertexBuffer);
    else DrawTextureLessTerrainSurface(context);
    for (z = firstTerrainDrawRow; z < endTerrainDrawRow; z++) {
        int index = firstDrawColumn + DAT_00b4c74c * z;
        int end = endDrawColumn + DAT_00b4c74c * z;
        for (; index < end; index++) {
            DAT_00b4c758[index].red = vertices[index].textureLight[0];
            DAT_00b4c758[index].green = vertices[index].textureLight[1];
            DAT_00b4c758[index].blue = vertices[index].textureLight[2];
        }
    }
    context->EnableBlendStateFlag(true);
    context->SetBlendFunc(4, 1);
    context->EnableTextureStateFlag(true, 0);
    context->SetTexEnvMode(1, 0);
    context->SetTexFiltering(1, 7, 0);
    context->SetTexWrapModes(3, 3, 0);
    DrawTexturedTerrainSurface(context, vertexBuffer);
    context->EnableBlendStateFlag(false);
    return true;
}
#pragma code_seg()
