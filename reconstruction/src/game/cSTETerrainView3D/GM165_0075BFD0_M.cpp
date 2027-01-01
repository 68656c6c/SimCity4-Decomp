#include "cSTETerrain.h"
#include "SC4DrawContext.h"
#include "cSTETerrainView3D.h"

struct cViewSettings_0075BFD0 { char pad_0x000[0x1fc]; bool isTerrainDrawn; };
struct cViewProperties_0075BFD0 { char pad_0x00[0xc]; cViewSettings_0075BFD0 *settings; };
extern cSC4PackedRenderState DAT_00b4c800;
extern char DAT_00b4c7bc;                           // DAT_00b4c800 is set
extern char DAT_00b4bc5c;                           // shows the pipes
#pragma code_seg(".text$0075BFD0")
bool cSTETerrainView3D::Update(SC4DrawContext *context)
{
    if (static_cast<cViewProperties_0075BFD0 *>(context->field_0x38)->settings->isTerrainDrawn) {
        if (terrain) {
            maxHeight = terrain->MaxHeight();
            minHeight = terrain->MinHeight();
        }
        cSTEVertBufExtn *vertexBuffer = cSTEVertBufExtn::GetVertexBufferExtension(context->driver);
        int savedOffset = context->depthOffset;
        context->SetDepthOffset(-3);
        if (!DAT_00b4c7bc) {
            DAT_00b4c800.PackRenderState(true, true, true, false, false, 1, true, 3, 1, 1, 0, 0.0f, -1, -1);
            DAT_00b4c7bc = 1;
        }
        context->SetRenderState(DAT_00b4c800);
        context->ResetModelViewTransform();
        if (context->field_0x50 == 0)
            DrawTerrainLayers(context, vertexBuffer);
        else
            DrawWaterLayers(context, vertexBuffer);
        if (vertexBuffer)
            vertexBuffer->ReleaseVertexBufferExtension();
        context->SetDepthOffset(savedOffset);
        if (context->field_0x50 == 0 && DAT_00b4bc5c)
            DrawPlumbingInfo(context);
    }
    return true;
}
#pragma code_seg()
