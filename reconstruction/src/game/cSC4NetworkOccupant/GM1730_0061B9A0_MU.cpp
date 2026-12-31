void *__cdecl Alloc_005e55e0_0061B9A0(unsigned n);
inline void *operator new(unsigned n) { return Alloc_005e55e0_0061B9A0(n); }
struct R_0061B9A0 { virtual void d0_0061B9A0(); virtual void AddRef(); virtual void Rel(); };
struct S {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual int s14(unsigned, R_0061B9A0*, int); };
struct NN_0061B9A0 : R_0061B9A0 { NN_0061B9A0(int); char unknown_0x04[0x10]; };
struct cSC4NetworkOccupant_0061B9A0 { char unknown_0x00[0xc]; S s; void SetPassageCeiling(int a); };
#pragma code_seg(".text$0061B9A0")
void cSC4NetworkOccupant_0061B9A0::SetPassageCeiling(int a)
{
    R_0061B9A0 *r = new NN_0061B9A0(a);
    if (r) r->AddRef();
    s.s14(0x4835c6a8, r, 0);
    if (r) r->Rel();
}
#pragma code_seg()
