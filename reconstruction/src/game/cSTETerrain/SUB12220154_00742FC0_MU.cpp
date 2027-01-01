#include "cSTETerrain.h"

extern "C" double __cdecl fabs(double);
#pragma intrinsic(sqrt, fabs)
extern float DAT_00b0d684_00742FC0;   // 1.0f
extern float DAT_00b0d620_00742FC0;   // smallest y of a face normal that is not a cliff
#pragma code_seg(".text$00742FC0")
void cSTETerrain::MarkCliff(int32_t cell, bool evenTriangle, bool oddTriangle)
{
    if (evenTriangle)
    {
        if (oddTriangle)
        {
            float height = vertices[vertexCountX + cell].height;
            float northEast = vertices[cell + 1].height - height;
            float north = vertices[cell].height - height;
            float east = vertices[vertexCountX + cell + 1].height - height;
            cS3DVector3 northEdge_00742FC0(0.0f, north, -16.0f);
            cS3DVector3 diagonal_00742FC0(16.0f, northEast, -16.0f);
            cS3DVector3 eastEdge_00742FC0(16.0f, east, 0.0f);
            cS3DVector3 normal1 = diagonal_00742FC0.Cross(northEdge_00742FC0);
            bool steep1 = (float)fabs(DAT_00b0d684_00742FC0 / normal1.Length() * normal1.y) < DAT_00b0d620_00742FC0;
            cS3DVector3 normal2 = eastEdge_00742FC0.Cross(diagonal_00742FC0);
            bool steep2 = (float)fabs(DAT_00b0d684_00742FC0 / normal2.Length() * normal2.y) < DAT_00b0d620_00742FC0;
            if (!steep1 || !steep2)
            {
                FlipInternalTriangulation(cell % vertexCountX, cell / vertexCountX, 1);
                vertices[cell].flags |= 0x800;
                if (steep1)
                {
                    vertices[cell].flags |= 8;
                    vertices[vertexCountX + cell].flags |= 8;
                    vertices[cell + 1].flags |= 8;
                }
                if (steep2)
                {
                    vertices[cell + 1].flags |= 8;
                    vertices[vertexCountX + cell].flags |= 8;
                    vertices[vertexCountX + cell + 1].flags |= 8;
                }
                return;
            }
        }
        vertices[cell].flags |= 8;
        vertices[vertexCountX + cell].flags |= 8;
        vertices[vertexCountX + cell + 1].flags |= 8;
    }
    if (oddTriangle)
    {
        vertices[cell].flags |= 8;
        vertices[vertexCountX + cell + 1].flags |= 8;
        vertices[cell + 1].flags |= 8;
    }
}
#pragma code_seg()
