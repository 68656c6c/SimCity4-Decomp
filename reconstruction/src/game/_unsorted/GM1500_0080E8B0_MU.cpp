#include <map>
#include "gzcom.h"
struct Ser_80E8B0_0080E8B0 : cIGZUnknown {
    virtual void s3_0080E8B0(); virtual void s4_0080E8B0();
    virtual unsigned long GetID();
};
struct Ref_80E8B0_0080E8B0 {
    cIGZUnknown *p;
    Ref_80E8B0_0080E8B0() : p(0) {}
    Ref_80E8B0_0080E8B0(const Ref_80E8B0_0080E8B0 &o) : p(o.p) { if (p) p->AddRef(); }
    ~Ref_80E8B0_0080E8B0() { if (p) p->Release(); }
    Ref_80E8B0_0080E8B0 &operator=(cIGZUnknown *n)
    {
        cIGZUnknown *old = p;
        if (n != old) {
            if (n) n->AddRef();
            p = n;
            if (old) old->Release();
        }
        return *this;
    }
};
struct IStream_80E8B0_0080E8B0 {
    virtual void s00_0080E8B0(); virtual void s01_0080E8B0(); virtual void s02_0080E8B0(); virtual void s03_0080E8B0();
    virtual void s04_0080E8B0(); virtual void s05_0080E8B0(); virtual void s06_0080E8B0();
    virtual bool GetUint16(unsigned short *);
    virtual void s08_0080E8B0();
    virtual bool GetUint32(unsigned long *);
    virtual bool GetSint32(long *);
    virtual void s0b_0080E8B0(); virtual void s0c_0080E8B0(); virtual void s0d_0080E8B0(); virtual void s0e_0080E8B0(); virtual void s0f_0080E8B0();
    virtual void s10_0080E8B0(); virtual void s11_0080E8B0();
    virtual bool GetError();
};
bool __cdecl SC4ReadGZSerializable_80E8B0_0080E8B0(IStream_80E8B0_0080E8B0 *s, unsigned long clsid, void *out, int flag);
struct Win_80E8B0_0080E8B0 {
    bool Read(IStream_80E8B0_0080E8B0 *s);
    char unknown_0x00[5];
    bool loaded;
    char pad_0x6[0x10 - 6];
    long a;
    char unknown_0x14[4];
    long b;
    char unknown_0x1c[4];
    long c;
    char unknown_0x24[4];
    std::map<unsigned long, Ref_80E8B0_0080E8B0> views;
};
#pragma code_seg(".text$0080E8B0")
bool Win_80E8B0_0080E8B0::Read(IStream_80E8B0_0080E8B0 *s)
{
    unsigned short version;
    s->GetUint16(&version);
    if (version != 4)
        return false;
    s->GetSint32(&a);
    s->GetSint32(&b);
    unsigned long count;
    s->GetUint32(&count);
    std::map<unsigned long, Ref_80E8B0_0080E8B0> &m = views;
    m.clear();
    for (unsigned long i = 0; i < count; ++i) {
        Ser_80E8B0_0080E8B0 *ser = 0;
        if (SC4ReadGZSerializable_80E8B0_0080E8B0(s, 0xe4fda3d4, &ser, 0)) {
            cIGZUnknown *view = 0;
            if (ser->QueryInterface(0xaa5e2247, (void **)&view)) {
                m[ser->GetID()] = view;
                view->Release();
                view = 0;
            }
            ser->Release();
        }
    }
    s->GetSint32(&c);
    loaded = true;
    return !s->GetError();
}
#pragma code_seg()
// @place 0080DFC0 ?_M_erase@?$_Rb_tree@KU?$pair@$$CBKURef_80E8B0_0080E8B0@@@_STL@@U?$_Select1st@U?$pair@$$CBKURef_80E8B0_0080E8B0@@@_STL@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKURef_80E8B0_0080E8B0@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBKURef_80E8B0_0080E8B0@@@_STL@@@2@@Z
