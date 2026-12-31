#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
extern cIGZPersistResourceManager *g_resMgr_00B43CA8_005FF420;
struct IGZIStream_005FF420 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual bool GetUint16(unsigned short&); virtual void vfn_0x20(); virtual bool GetUint32(uint32_t &);
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual bool GetError(); };
struct AutoRef_005447B0_005FF420 { cIGZUnknown *p; AutoRef_005447B0_005FF420& operator=(cIGZUnknown *o); };
struct cSCPropertyHolder_005FF420 { char unknown_0x00[0x18]; bool Read(IGZIStream_005FF420*); };
struct PropHolderRes_005FF420_005FF420 : cSCPropertyHolder_005FF420 {
    AutoRef_005447B0_005FF420 res;
    bool Read(IGZIStream_005FF420 *s);
};
#pragma code_seg(".text$005FF420")
bool PropHolderRes_005FF420_005FF420::Read(IGZIStream_005FF420 *s)
{
    unsigned short ver;
    s->GetUint16(ver);
    if (ver != 2)
        return false;
    bool ok = cSCPropertyHolder_005FF420::Read(s);
    if (ok) {
        cGZPersistResourceKey key;
        cIGZUnknown *obj;
        s->GetUint32(key.group);
        s->GetUint32(key.type);
        s->GetUint32(key.instance);
        if (key.group || key.type || key.instance) {
            if (g_resMgr_00B43CA8_005FF420->GetResource(key, 0xa52160f5, (void**)&obj, 0, 0)) {
                res = obj;
                obj->Release();
            }
        } else {
            cIGZUnknown *o = res.p;
            if (o) {
                res.p = 0;
                o->Release();
            }
        }
    }
    return ok && !s->GetError();
}
#pragma code_seg()
