#include "cS3DVector3.h"
#include "cS3DVector2.h"
#include "cISC4NetworkOccupant.h"
#include "cSC4NetworkTool.h"

struct cTriangleIndices_00643B70 { long a, b, c; };
extern const cTriangleIndices_00643B70 g_aa8f4c, g_aa8f58_00643B70;
inline const cS3DVector3 &AsVector(const float (&corner)[3]) { return reinterpret_cast<const cS3DVector3 &>(corner); }

#pragma code_seg(".text$00643B70")
void cSC4NetworkTool::AddSupportColumnToOccupant(cISC4NetworkOccupant *occupant, const float (*top)[3], const float (*bottom)[3], bool reversed)
{
    const float kTexturesPerMetre = 0.0625f;
    const cTriangleIndices_00643B70 &indices = reversed ? g_aa8f58_00643B70 : g_aa8f4c;
    cS3DVector3 vertices[3];
    cS3DVector2 texCoords[3];
    for (int i = 0; i < 4; ++i)
    {
        int next = (i + 1) & 3;
        cS3DVector2 corners[4] = {
            cS3DVector2(0.0f, top[i][1] * kTexturesPerMetre), cS3DVector2(0.0f, bottom[i][1] * kTexturesPerMetre),
            cS3DVector2(1.0f, bottom[next][1] * kTexturesPerMetre), cS3DVector2(1.0f, top[next][1] * kTexturesPerMetre) };
        vertices[0] = AsVector(top[i]);
        vertices[1] = AsVector(bottom[i]);
        vertices[2] = AsVector(bottom[next]);
        texCoords[0] = corners[0];
        texCoords[1] = corners[1];
        texCoords[2] = corners[2];
        occupant->AddPart(&vertices->x, &texCoords->x, reinterpret_cast<const uint32_t *>(&indices), 0x8080000);
        vertices[1] = AsVector(bottom[next]);
        vertices[2] = AsVector(top[next]);
        texCoords[1] = corners[2];
        texCoords[2] = corners[3];
        occupant->AddPart(&vertices->x, &texCoords->x, reinterpret_cast<const uint32_t *>(&indices), 0x8080000);
    }
    vertices[0] = AsVector(top[0]);
    vertices[1] = AsVector(top[1]);
    vertices[2] = AsVector(top[2]);
    texCoords[0] = cS3DVector2(0.0f, 0.0f);
    texCoords[1] = cS3DVector2(0.0f, 1.0f);
    texCoords[2] = cS3DVector2(1.0f, 1.0f);
    occupant->AddPart(&vertices->x, &texCoords->x, reinterpret_cast<const uint32_t *>(&indices), 0x912220e);
    vertices[1] = AsVector(top[2]);
    vertices[2] = AsVector(top[3]);
    texCoords[1] = cS3DVector2(1.0f, 1.0f);
    texCoords[2] = cS3DVector2(1.0f, 0.0f);
    occupant->AddPart(&vertices->x, &texCoords->x, reinterpret_cast<const uint32_t *>(&indices), 0x912220e);
}
#pragma code_seg()
