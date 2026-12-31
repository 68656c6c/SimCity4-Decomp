#include "cS3DVector3.h"
#include "cS3DVector2.h"

struct cTriangleIndices_00643B70 { long a, b, c; };
struct cSC4NetworkOccupant_00643B70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70_00643B70(); virtual void vfn_0x74_00643B70(); virtual void vfn_0x78_00643B70();
    virtual void AddPart(const cS3DVector3 *vertices, const cS3DVector2 *texCoords, const cTriangleIndices_00643B70 &indices, unsigned long texture);   // +0x7c
};
extern const cTriangleIndices_00643B70 g_aa8f4c, g_aa8f58_00643B70;
struct cSC4NetworkTool_00643B70 { static void AddSupportColumnToOccupant(cSC4NetworkOccupant_00643B70 *occupant, const cS3DVector3 *top, const cS3DVector3 *bottom, bool reversed); };
#pragma code_seg(".text$00643B70")
void cSC4NetworkTool_00643B70::AddSupportColumnToOccupant(cSC4NetworkOccupant_00643B70 *occupant, const cS3DVector3 *top, const cS3DVector3 *bottom, bool reversed)
{
    const float kTexturesPerMetre = 0.0625f;
    const cTriangleIndices_00643B70 &indices = reversed ? g_aa8f58_00643B70 : g_aa8f4c;
    cS3DVector3 vertices[3];
    cS3DVector2 texCoords[3];
    for (int i = 0; i < 4; ++i)
    {
        int next = (i + 1) & 3;
        cS3DVector2 corners[4] = {
            cS3DVector2(0.0f, top[i].y * kTexturesPerMetre), cS3DVector2(0.0f, bottom[i].y * kTexturesPerMetre),
            cS3DVector2(1.0f, bottom[next].y * kTexturesPerMetre), cS3DVector2(1.0f, top[next].y * kTexturesPerMetre) };
        vertices[0] = top[i];
        vertices[1] = bottom[i];
        vertices[2] = bottom[next];
        texCoords[0] = corners[0];
        texCoords[1] = corners[1];
        texCoords[2] = corners[2];
        occupant->AddPart(vertices, texCoords, indices, 0x8080000);
        vertices[1] = bottom[next];
        vertices[2] = top[next];
        texCoords[1] = corners[2];
        texCoords[2] = corners[3];
        occupant->AddPart(vertices, texCoords, indices, 0x8080000);
    }
    vertices[0] = top[0];
    vertices[1] = top[1];
    vertices[2] = top[2];
    texCoords[0] = cS3DVector2(0.0f, 0.0f);
    texCoords[1] = cS3DVector2(0.0f, 1.0f);
    texCoords[2] = cS3DVector2(1.0f, 1.0f);
    occupant->AddPart(vertices, texCoords, indices, 0x912220e);
    vertices[1] = top[2];
    vertices[2] = top[3];
    texCoords[1] = cS3DVector2(1.0f, 1.0f);
    texCoords[2] = cS3DVector2(1.0f, 0.0f);
    occupant->AddPart(vertices, texCoords, indices, 0x912220e);
}
#pragma code_seg()
