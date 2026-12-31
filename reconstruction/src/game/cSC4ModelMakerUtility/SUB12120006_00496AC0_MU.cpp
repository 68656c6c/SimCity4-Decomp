void RZSTLFree(void *block);
struct Props_00496AC0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char Has(unsigned); };
struct UObj_00496AC0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct Occ_00496AC0 {
    virtual char QI(unsigned, UObj_00496AC0 **);
        virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
        virtual void vfn_0x14();
        virtual Props_00496AC0 *GetProps(); virtual unsigned Kind();
};
struct VecU_00496AC0 {
    unsigned *b, *e, *c;
    __forceinline VecU_00496AC0() { b = 0; e = 0; c = 0; }
    __forceinline ~VecU_00496AC0() { if (b) RZSTLFree(b); }
};
struct Ref_00496AC0 {
    UObj_00496AC0 *p;
    __forceinline Ref_00496AC0() { p = 0; }
    __forceinline ~Ref_00496AC0() { if (p) p->Release(); }
};
extern "C" char FUN_005ff510_00496AC0(Props_00496AC0 *, unsigned, VecU_00496AC0 *);
#pragma code_seg(".text$00496AC0")
extern "C" bool FUN_00496ac0_00496AC0(Occ_00496AC0 *o, unsigned *arr, unsigned n) {
    VecU_00496AC0 v;
    if (FUN_005ff510_00496AC0(o->GetProps(), 0xea123cef, &v)) {
        if (o->Kind() == 0xa823821e && !o->GetProps()->Has(0x4a70d491)) {
            Ref_00496AC0 r;
            if (o->QI(0x2977aa47, &r.p)) {
                int cnt = v.e - v.b;
                if (cnt == 1) {
                    for (unsigned i = 0; i < n; i++)
                        if (arr[i] == v.b[0]) return true;
                }
                if (!(cnt & 1)) {
                    for (int j = 0; j < cnt; j += 2)
                        for (unsigned i = 0; i < n; i++)
                            if (arr[i] == v.b[j + 1]) return true;
                }
            }
        } else {
            if (v.b != v.e) {
                for (unsigned i = 0; i < n; i++)
                    if (arr[i] == v.b[0]) return true;
            }
        }
    }
    return false;
}
#pragma code_seg()
