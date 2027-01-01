#include "cIGZOStream.h"
#include "cSTESurfaceWater.h"

class cSC4AutoSaveStream
{
public:
    cSC4AutoSaveStream(cIGZPersistDBSegment *segment, uint32_t type, uint32_t group, uint32_t instance, uint16_t version);   // 0x005D9F00
    ~cSC4AutoSaveStream();
    bool IsOpen();   // 0x005D9670
    char pad_0x00[8];
    cIGZOStream *stream;   // +0x08
    uint16_t version;
};
cIGZOStream &operator<<(cIGZOStream &stream, const cS3DVector3 &vector);   // 0x005DA580

#pragma code_seg(".text$0073D090")
bool cSTESurfaceWater::SaveWaterInfo(cIGZPersistDBSegment *segment) const
{
    cSC4AutoSaveStream record(segment, 0x8a91e7ef, 0xe98f9525, 4, 1);
    if (record.IsOpen())
    {
        uint32_t count = terrain->vertexCount;
        record.stream->SetUint32(count);
        for (uint32_t i = 0; i < count; i++)
        {
            record.stream->SetFloat32(vertices[i].depth);
            record.stream->SetFloat32(vertices[i].source);
            record.stream->SetFloat32(vertices[i].stepDepth[0]);
            record.stream->SetFloat32(vertices[i].stepDepth[1]);
            *record.stream << vertices[i].velocity;
            record.stream->SetFloat32(vertices[i].sediment);
        }
        return true;
    }
    return false;
}
#pragma code_seg()
