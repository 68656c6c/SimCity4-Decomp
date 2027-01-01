#include "cIGZOStream.h"
#include "cSTESurfaceWater.h"

class cRecord_0073DD40
{
public:
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
    virtual cIGZPersistDBSegment *GetSegment();
};
class cRecordStream_0073DD40 : public cIGZUnknown           // interface 0x6999a8fb, its name is not known
{
public:
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual cRecord_0073DD40 *GetRecord();                  // +0x64
};
void SC4WriteGZSerializable(cIGZOStream &stream, const cIGZUnknown *object);   // 0x005D99A0

#pragma code_seg(".text$0073DD40")
bool cSTESurfaceWater::Write(cIGZOStream &stream)
{
    stream.SetUint16(1);
    SC4WriteGZSerializable(stream, static_cast<cIGZSerializable *>(terrain.p));
    cRecordStream_0073DD40 *result = 0;
    stream.QueryInterface(0x6999a8fb, reinterpret_cast<void **>(&result));
    cRecordStream_0073DD40 *recordStream = result;
    cRecord_0073DD40 *record = 0;
    if (recordStream) {
        recordStream->Release();
        record = recordStream->GetRecord();
    }
    return SaveWaterInfo(record ? record->GetSegment() : 0);
}
#pragma code_seg()
