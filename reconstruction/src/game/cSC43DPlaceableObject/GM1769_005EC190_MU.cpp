#include <vector>
struct L { virtual void vfn_0x00(); virtual void AddRef(); virtual void Rel();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c();
    virtual void Set(unsigned p, bool b); };
struct F_005EC190 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual L *S18(unsigned char a); };
F_005EC190 *__fastcall Fn_00602160_005EC190();
struct cSC43DPlaceableObject_005EC190 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual bool Q_005EC190();
    char pad_0x4[0x10-4]; std::vector<unsigned> v; L *l;
    char pad_0x20[0x2c-0x20]; unsigned char flags;
    bool AddOverlay(unsigned p);
};
#pragma code_seg(".text$005EC190")
bool cSC43DPlaceableObject_005EC190::AddOverlay(unsigned p)
{
    v.push_back(p);
    if (!l) {
        L *n = Fn_00602160_005EC190()->S18(0);
        L *o = l;
        if (n != o) {
            if (n) n->AddRef();
            l = n;
            if (o) o->Rel();
        }
    }
    l->Set(p, (flags & 1) && Q_005EC190());
    return true;
}
#pragma code_seg()
