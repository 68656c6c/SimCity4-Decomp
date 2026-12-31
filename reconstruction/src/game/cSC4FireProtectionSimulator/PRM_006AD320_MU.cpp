struct A_006AD320_006AD320 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void M12(unsigned id, int v); };
struct B_006AD320_006AD320 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void e0_006AD320(); virtual void e1_006AD320(); virtual void e2_006AD320(); virtual float *G(); };
struct Itf_006AD320_006AD320 { virtual bool QI(unsigned id, void **out); virtual void v1_006AD320(); virtual void Release(); };
struct O_006AD320_006AD320 {
    virtual void s0_006AD320(); virtual void AddRef(); virtual void Release(); virtual void s3_006AD320(); virtual void s4_006AD320();
    virtual void M5(unsigned v);
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void b0_006AD320(); virtual void b1_006AD320();
    virtual void M12(void *o);
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80();
    virtual void M33(void *o);
};
struct R_006AD320_006AD320 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void M4(O_006AD320_006AD320 *o, int x); };
struct M_006AD320_006AD320 { O_006AD320_006AD320 *FUN_009134d6(); };
void *__cdecl FUN_009133da_006AD320(unsigned n);
extern A_006AD320_006AD320 *DAT_00b43dc0_006AD320;
extern B_006AD320_006AD320 *DAT_00b43d98_006AD320;
struct C_006AD320_006AD320 {
    char unknown_0x00[0x68]; R_006AD320_006AD320 *r; char pad_0x6c[0x90 - 0x6c]; float f90, f94;
    void ProtectionEndOfCycle();
};
#pragma code_seg(".text$006AD320")
void C_006AD320_006AD320::ProtectionEndOfCycle()
{
    A_006AD320_006AD320 *a = DAT_00b43dc0_006AD320;
    a->M12(0x2a11d203, (int)(f94 * 1.0e+02f));
    a->M12(0x2a11d204, (int)f90);
    B_006AD320_006AD320 * c_213 = DAT_00b43d98_006AD320;
    float t = f94 * 1.0e+02f;
    a->M12(0xaaad4d87, (int)((1.0e+02f * *c_213->G() + t) * 0.5f));
    Itf_006AD320_006AD320 *loc = 0;
    ((Itf_006AD320_006AD320 *)((char *)this - 8))->QI(1, (void **)&loc);
    void *m = FUN_009133da_006AD320(0x2c);
    O_006AD320_006AD320 *o = m ? ((M_006AD320_006AD320 *)m)->FUN_009134d6() : 0;
    o->AddRef();
    o->M5(0x68f54ce0);
    o->M12(loc);
    o->M33(loc);
    r->M4(o, 0);
    o->Release();
    if (loc)
    {
        loc->Release();
    }
}
#pragma code_seg()
