#include <vector>
struct cIGlyphTexG_0042F4A0 { virtual void QI_0042F4A0(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c();
    virtual bool IsValid(); };
struct ARefG42_0042F4A0 {
    cIGlyphTexG_0042F4A0 *p;
    ARefG42_0042F4A0(cIGlyphTexG_0042F4A0 *q) : p(q) { if (p) p->AddRef(); }
    ARefG42_0042F4A0(const ARefG42_0042F4A0 &o) : p(o.p) { if (p) p->AddRef(); }
    ~ARefG42_0042F4A0() { if (p) p->Release(); }
    ARefG42_0042F4A0 &operator=(const ARefG42_0042F4A0 &o);
};
struct GlyphSet42_0042F4A0 {
    char unknown_0x00[0x14];
    cIGlyphTexG_0042F4A0 **textures;
    bool GetActiveMySims(std::vector<ARefG42_0042F4A0> &out);
};
#pragma code_seg(".text$0042F4A0")
bool GlyphSet42_0042F4A0::GetActiveMySims(std::vector<ARefG42_0042F4A0> &out)
{
    bool none = true;
    out.clear();
    for (int i = 0; i < 5; i++)
    {
        cIGlyphTexG_0042F4A0 *t = textures[i];
        if (t && t->IsValid())
        {
            out.push_back(ARefG42_0042F4A0(t));
            none = false;
        }
    }
    return !none;
}
#pragma code_seg()

