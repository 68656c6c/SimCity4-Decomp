// cSC4NetworkOccupant::UpdateLighting: lights the four corner vertices, then every triangle added by
// AddPart() with one flat colour, and marks the lighting as valid.
#include <math.h>
#pragma intrinsic(sqrt)
#include "cISC4LightingManager.h"
#include "cSC4NetworkOccupant.h"

extern float g_unsetComponent_00B4525C_0061BB60;

inline void SetColor_0061BB60(cSC4NetworkOccupant::tVertex &vertex, const unsigned char &red, const unsigned char &green, const unsigned char &blue)
{
    vertex.red = red;
    vertex.green = green;
    vertex.blue = blue;
}

void GetNormalToTriangle_0061BB60(const cS3DVector3* a, const cS3DVector3* b, const cS3DVector3* c, cS3DVector3* normal);

#pragma code_seg(".text$0061BB60")
void cSC4NetworkOccupant::UpdateLighting(cISC4LightingManager *lighting)
{
    for (int corner = 0; corner < 4; corner++)
    {
        cS3DVector3 position(corners[corner].GetPosition());
        lighting->GetTerrainLighting(position, corners[corner].red, corners[corner].green, corners[corner].blue);
    }

    if (!triangles.empty())
    {
        int count = triangles.size();
        for (int i = 0; i < count; i++)
        {
            cS3DVector3 normal(g_unsetComponent_00B4525C_0061BB60);
            cS3DVector3 points[3] = { triangles[i].vertices[0].GetPosition(),
                                      triangles[i].vertices[1].GetPosition(),
                                      triangles[i].vertices[2].GetPosition() };
            GetNormalToTriangle_0061BB60(&points[0], &points[1], &points[2], &normal);

            float scale = 1.0f / (float)sqrt(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
            normal.x *= scale;
            normal.y *= scale;
            normal.z *= scale;

            unsigned char color[3];
            lighting->GetColor(points[0], normal, color[0], color[1], color[2]);
            SetColor_0061BB60(triangles[i].vertices[0], color[0], color[1], color[2]);
            SetColor_0061BB60(triangles[i].vertices[1], color[0], color[1], color[2]);
            SetColor_0061BB60(triangles[i].vertices[2], color[0], color[1], color[2]);
        }
    }
    SetNetworkFlag(kLightingValid);
}
#pragma code_seg()
