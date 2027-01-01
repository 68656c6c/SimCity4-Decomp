#include "cRZRect.h"
#include "cRZAutoRefCount.h"
#include "cIGZBuffer.h"
#include "cIGZGraphicSystem.h"

extern "C" cIGZGraphicSystem *DAT_00b43c9c_005DD180;
typedef cRZAutoRefCount<cIGZBuffer> BufferPtr_005DD180;
#pragma code_seg(".text$005DD180")
// returns the average of the four equally sized 32-bit buffers
cIGZBuffer *AverageBuffers_005DD180(BufferPtr_005DD180 *sources)
{
    cRZRect area = *sources[0]->GetBufferArea();
    int width = area.Width();
    int height = area.Height();
    BufferPtr_005DD180 result;
    if (!DAT_00b43c9c_005DD180->CreateBuffer(result.AsPPObj()))
        return 0;
    if (!result->Init(area.Width(), area.Height(), cGZBufferColorType(9, 0x20)))
        return 0;
    if (result->Lock(0x8040))
    {
        if (sources[0]->Lock(0x40))
        {
            if (sources[1]->Lock(0x40))
            {
                if (sources[2]->Lock(0x40))
                {
                    if (sources[3]->Lock(0x40))
                    {
                        unsigned *target = static_cast<unsigned *>(result->GetColorSurfaceBits());
                        unsigned *source0 = static_cast<unsigned *>(sources[0]->GetColorSurfaceBits());
                        unsigned *source1 = static_cast<unsigned *>(sources[1]->GetColorSurfaceBits());
                        unsigned *source2 = static_cast<unsigned *>(sources[2]->GetColorSurfaceBits());
                        unsigned *source3 = static_cast<unsigned *>(sources[3]->GetColorSurfaceBits());
                        int targetStride = result->GetColorSurfaceStride();
                        int stride0 = sources[0]->GetColorSurfaceStride();
                        int stride1 = sources[1]->GetColorSurfaceStride();
                        int stride2 = sources[2]->GetColorSurfaceStride();
                        int stride3 = sources[3]->GetColorSurfaceStride();
                        for (int y = 0; y < height; ++y)
                        {
                            for (int x = 0; x < width; ++x)
                            {
                                unsigned color0 = source0[x];
                                unsigned color1 = source1[x];
                                unsigned color2 = source2[x];
                                unsigned color3 = source3[x];
                                target[x] = ((((color3 & 0x30303) + (color2 & 0x30303) + (color1 & 0x30303) + (color0 & 0x30303) + 2) & 0xc0c0c)
                                    + (color3 & 0xfcfcfc) + (color2 & 0xfcfcfc) + (color1 & 0xfcfcfc) + (color0 & 0xfcfcfc)) >> 2;
                            }
                            target = (unsigned *)((char *)target + targetStride);
                            source0 = (unsigned *)((char *)source0 + stride0);
                            source1 = (unsigned *)((char *)source1 + stride1);
                            source2 = (unsigned *)((char *)source2 + stride2);
                            source3 = (unsigned *)((char *)source3 + stride3);
                        }
                        sources[3]->Unlock(0x40);
                    }
                    sources[2]->Unlock(0x40);
                }
                sources[1]->Unlock(0x40);
            }
            sources[0]->Unlock(0x40);
        }
        result->Unlock(0x8040);
    }
    if (result)
        result->AddRef();
    return result;
}
#pragma code_seg()
