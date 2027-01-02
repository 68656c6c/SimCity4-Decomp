#include "DX7Driver.h"

namespace nRZSimGL { uint32_t StandardVFStride(uint32_t format); }   // 0x008D0370

namespace nSGLDX7
{
#pragma code_seg(".text$00881EC0")
void cGDriver::InterleavedArrays(uint32_t gdVertexFormat, int32_t stride, const void *pointer)
{
    if (!arraysDirty)
    {
        arraysDirty = true;
    }
    vertexStride = stride;
    vertexFormatSize = nRZSimGL::StandardVFStride(gdVertexFormat);
    if (stride == 0)
    {
        vertexStride = vertexFormatSize;
    }
    vertexFormat = gdVertexFormat;
    vertexPointer = pointer;
}

}  // namespace nSGLDX7
#pragma code_seg()
#pragma code_seg()
