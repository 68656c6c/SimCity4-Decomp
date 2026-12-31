struct Var_61B {
    virtual void q(); virtual void AddRef(); virtual void Release();
    int d[4];
    Var_61B(unsigned char);
    ~Var_61B();
};
struct Prop_61B {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void s7(const Var_61B &); };
struct PH_61B {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual Prop_61B *s9(unsigned);
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void s14(unsigned, Var_61B *, int); };
struct Ref_61B {
    Var_61B *p;
    __forceinline Ref_61B(Var_61B *x) : p(x) { if (p) p->AddRef(); }
    __forceinline ~Ref_61B() { if (p) p->Release(); }
};
struct Occ_61B {
    char unknown_0x00[0xc]; PH_61B ph;
    void SetOneWayDirections(unsigned char d);
};
#pragma code_seg(".text$0061B9F0")
void Occ_61B::SetOneWayDirections(unsigned char d)
{
    Prop_61B *p = ph.s9(0x4835c6aa);
    if (p) {
        p->s7(Var_61B(d));
        return;
    }
    if (d) {
        Ref_61B r(new Var_61B(d));
        ph.s14(0x4835c6aa, r.p, 0);
    }
}
#pragma code_seg()




