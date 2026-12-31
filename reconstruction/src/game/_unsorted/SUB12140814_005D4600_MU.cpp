#include <algorithm>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V32 V16 V16
struct Key_5D4600_005D4600 {
    unsigned type, group, instance;
    __forceinline Key_5D4600_005D4600(unsigned t, unsigned g, unsigned i) : type(t), group(g), instance(i) {}
};
struct RawStream_5D4600_005D4600 {
    V32 V16 V4 virtual unsigned GetAvailable(); V1 virtual unsigned Tell(); virtual void Seek(unsigned pos);
};
struct Stream_5D4600_005D4600 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
        virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
        virtual void vfn_0x1c(); virtual void vfn_0x20();
        virtual void GetUint32(unsigned &v);
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual RawStream_5D4600_005D4600 *GetRaw();
};
struct Db_5D4600_005D4600 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual bool OpenStream(const Key_5D4600_005D4600 &k, Stream_5D4600_005D4600 **out); virtual bool CloseStream(Stream_5D4600_005D4600 *s); };
struct Readable_5D4600_005D4600 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual bool Read(Stream_5D4600_005D4600 *s); };
struct Entry_5D4600_005D4600 { unsigned count; unsigned check; };
struct EntryMap_5D4600_005D4600 { int d[3]; Entry_5D4600_005D4600 &operator[](const unsigned &k); };
struct StreamRef_5D4600_005D4600 {
    Stream_5D4600_005D4600 *p;
    __forceinline StreamRef_5D4600_005D4600() : p(0) {}
    __forceinline ~StreamRef_5D4600_005D4600() { if (p) p->Release(); }
    __forceinline Stream_5D4600_005D4600 **AsPPObj() {
        if (p) {
            Stream_5D4600_005D4600 *t = p;
            p = 0;
            t->Release();
        }
        return &p;
    }
    __forceinline Stream_5D4600_005D4600 *operator->() const { return p; }
};
static const unsigned kMaxRecord_5D4600 = 250000;
class cDbSaver_5D4600_005D4600 {
public:
    char unknown_0x00[0x1c];
    EntryMap_5D4600_005D4600 entries;
    char pad_0x28[0x34 - 0x28];
    Db_5D4600_005D4600 *db;
    bool CheckRecord_005D4600(RawStream_5D4600_005D4600 *s, unsigned len, unsigned *crc);
    bool LoadRecord(Readable_5D4600_005D4600 *obj, unsigned type, unsigned id);
};
#pragma code_seg(".text$005D4600")
bool cDbSaver_5D4600_005D4600::LoadRecord(Readable_5D4600_005D4600 *obj, unsigned type, unsigned id)
{
    bool result = false;
    StreamRef_5D4600_005D4600 stream;
    Key_5D4600_005D4600 key(0x499b23fe, 0x299b2d1b, 0);
    Entry_5D4600_005D4600 &e = entries[id];
    key.type = id;
    key.group = 0x299b2d1b;
    key.instance = 0;
    Db_5D4600_005D4600 *d = db;
    if (d->OpenStream(key, stream.AsPPObj())) {
        RawStream_5D4600_005D4600 *raw = stream->GetRaw();
        unsigned n = e.count;
        if (n < 10000000) {
            while (n--) {
                unsigned pos = raw->Tell();
                unsigned size;
                stream->GetUint32(size);
                if (size <= raw->GetAvailable() + pos) {
                    unsigned crcStored;
                    stream->GetUint32(crcStored);
                    unsigned len = size - 8;
                    unsigned m = std::min(len, kMaxRecord_5D4600);
                    unsigned crc = 0;
                    if (CheckRecord_005D4600(raw, m, &crc) && (result = crcStored == crc)) {
                        unsigned recType;
                        stream->GetUint32(recType);
                        if (recType == type) {
                            try {
                                result = obj->Read(stream.p);
                            } catch (...) {
                                raw->Seek(pos + size);
                                result = false;
                                break;
                            }
                            if (result)
                                raw->Tell();
                            break;
                        }
                        raw->Seek(pos + size);
                        continue;
                    }
                    raw->Seek(pos + size);
                }
                result = false;
                break;
            }
        } else
            result = false;
        if (!db->CloseStream(stream.p))
            result = false;
        if (e.check != e.count)
            result = false;
    } else
        result = false;
    return result;
}
#pragma code_seg()
