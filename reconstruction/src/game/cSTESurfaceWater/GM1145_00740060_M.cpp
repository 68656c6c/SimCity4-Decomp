#include "cIGZIStream.h"
#include "cSTESurfaceWater.h"

class cSC4AutoLoadStream
{
public:
    cSC4AutoLoadStream(cIGZPersistDBSegment *segment, uint32_t type, uint32_t group, uint32_t instance);   // 0x005D9AC0
    ~cSC4AutoLoadStream();
    bool IsOpen();   // 0x005D9670
    char pad_0x00[8];
    cIGZIStream *stream;   // +0x08
    uint16_t version;
};
cIGZIStream &operator>>(cIGZIStream &stream, cS3DVector3 &vector);   // 0x005DA550

#pragma code_seg(".text$00740060")
bool cSTESurfaceWater::LoadWaterInfo(cIGZPersistDBSegment *segment)
{
    cSC4AutoLoadStream record(segment, 0x8a91e7ef, 0xe98f9525, 4);
    if (record.IsOpen() && record.version <= 1)
    {
        uint32_t count;
        record.stream->GetUint32(count);
        vertices.resize(count);
        for (uint32_t i = 0; i < count; i++)
        {
            record.stream->GetFloat32(vertices[i].depth);
            record.stream->GetFloat32(vertices[i].source);
            record.stream->GetFloat32(vertices[i].stepDepth[0]);
            record.stream->GetFloat32(vertices[i].stepDepth[1]);
            *record.stream >> vertices[i].velocity;
            record.stream->GetFloat32(vertices[i].sediment);
        }
        return true;
    }
    return false;
}
#pragma code_seg()
