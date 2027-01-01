#include "cIGZIStream.h"
#include "cSTESurfaceWater.h"

bool SC4ReadGZSerializable(cIGZIStream &stream, uint32_t interfaceID, void **object, bool);   // 0x005D9730
cIGZPersistDBSegment *GetSegment_0045BA70(cIGZIStream &stream);   // 0x0045BA70

#pragma code_seg(".text$00740490")
bool cSTESurfaceWater::Read(cIGZIStream &stream)
{
    uint16_t version;
    stream.GetUint16(version);
    if (version > 1) return false;
    SC4ReadGZSerializable(stream, 0xc70bd37e, reinterpret_cast<void **>(&terrain), false);
    return LoadWaterInfo(GetSegment_0045BA70(stream));
}
#pragma code_seg()
