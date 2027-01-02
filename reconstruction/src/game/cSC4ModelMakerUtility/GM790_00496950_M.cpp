void RZSTLFree(void *block);
struct Props { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char Has(unsigned); };
struct UObj { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c();
    virtual int Zone(); };
struct Occ {
    virtual char QI(unsigned, UObj **);
        virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
        virtual void vfn_0x14();
        virtual Props *GetProps(); virtual unsigned Kind();
};
struct VecU {
    unsigned *b, *e, *c;
    __forceinline VecU() { b = 0; e = 0; c = 0; }
    __forceinline ~VecU() { if (b) RZSTLFree(b); }
};
struct Ref {
    UObj *p;
    __forceinline Ref() { p = 0; }
    __forceinline ~Ref() { if (p) p->Release(); }
};
extern "C" char FUN_005ff510(Props *, unsigned, VecU *);
#pragma code_seg(".text$00496950")
extern "C" unsigned GetOccupantModelClass(Occ *o) {
    VecU v;
    if (FUN_005ff510(o->GetProps(), 0xea123cef, &v)) {
        if (o->Kind() == 0xa823821e && !o->GetProps()->Has(0x4a70d491)) {
            Ref r;
            if (o->QI(0x2977aa47, &r.p)) {
                int z = r.p->Zone();
                int n = v.e - v.b;
                if (n == 1) {
                    unsigned res;
                    if (z == 0) res = v.b[0];
                    else res = 0;
                    return res;
                }
                if (!(n & 1)) {
                    for (int i = 0; i < n; i += 2) {
                        if ((int)v.b[i] == z)
                            return v.b[i + 1];
                    }
                }
            }
        } else {
            if ((unsigned)(v.e - v.b) > 0)
                return v.b[0];
        }
    }
    return 0;
}
#pragma code_seg()
