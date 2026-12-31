// Vertex array copy dispatcher of the Direct3D 7 driver (nSGLDX7, names inferred): picks the
// copy routine for an expanded client vertex format; any exception makes it return false.
#include <string.h>
#pragma function(memcpy)
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

uint32_t GDExpandVertexFormat_00889280(int format);   // 0x008D01F0

namespace nSGLDX7
{
void CopyVertices3_00889280(uint32_t *dst, const uint32_t *src, int srcStride, int count);        // 0x0088C680
void CopyVertices4_00889280(uint32_t *dst, const uint32_t *src, int srcStride, int count);        // 0x0088C6D0
void CopyVertices3Plus2_00889280(uint32_t *dst, const uint32_t *src, int srcStride, int count);   // 0x0088C720
void CopyVertices3Plus4_00889280(uint32_t *dst, const uint32_t *src, int srcStride, int count);   // 0x0088C770
void CopyVertices6_00889280(uint32_t *dst, const uint32_t *src, int srcStride, uint32_t count);   // 0x0088C7D0

class cPrimitiveManager_00889280
{
public:
	bool ConvertVertices(int format, int strideBytes, uint32_t count, const uint32_t *src, uint32_t *dst);
};
#pragma code_seg(".text$00889280")

bool cPrimitiveManager_00889280::ConvertVertices(int format, int strideBytes, uint32_t count, const uint32_t *src, uint32_t *dst)
{
    uint32_t kind = GDExpandVertexFormat_00889280(format);
    int stride = strideBytes >> 2;
    // strides that are not whole dwords have no copy routine
    kind = static_cast<uint8_t>(strideBytes & 3) ? 0 : kind;
    __try
    {
        if (kind == 0x80000001)
            CopyVertices3_00889280(dst, src, stride, count);
        else if (kind == 0x80000101)
            CopyVertices4_00889280(dst, src, stride, count);
        else if (kind == 0x80004001)
            CopyVertices3Plus2_00889280(dst, src, stride, count);
        else if (kind == 0x80008001)
            CopyVertices3Plus4_00889280(dst, src, stride, count);
        else if (kind == 0x80004101)
            CopyVertices6_00889280(dst, src, stride, count);
        else if (kind == 0x80008101 && strideBytes == 0x20)
            memcpy(dst, src, count << 5);
        return true;
    }
    __except (1)
    {
        return false;
    }
}

}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
