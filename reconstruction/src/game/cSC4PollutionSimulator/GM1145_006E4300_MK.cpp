extern const float DAT_00ab2554;
void RZSTLFree(void *block);
bool __cdecl FUN_005fd480(void *h, unsigned a, unsigned *o);
struct G370PH_006E4300 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void c0(); virtual void *Get(unsigned id); };
struct G370Occ_006E4300 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void x0(); virtual void x1(); virtual G370PH_006E4300 *Holder(); };
struct G370O34_006E4300 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void c0(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void h0(); virtual void h1(); virtual void h2(); virtual bool v31(G370Occ_006E4300 *o); };
struct G370Cv_006E4300 {
    void *b; int x[3];
    void Ctor_007d0410();
    void Set_005f4620(void *p);
    float Out_005f4250(float v);
    void Free() { if (b) RZSTLFree(b); }
};
bool __cdecl FUN_005fd4f0(G370PH_006E4300 *ph, unsigned id, float *out);
struct cSC4PollutionSimulator_006E4300 {
    char unknown_0x00[0x34]; G370O34_006E4300 *o; char pad_0x38[0x228 - 0x38]; float f228;
    bool GetCurrentCapacity(unsigned a, G370Occ_006E4300 *oc, unsigned *out);
};
#pragma code_seg(".text$006E4300")
bool cSC4PollutionSimulator_006E4300::GetCurrentCapacity(unsigned a, G370Occ_006E4300 *oc, unsigned *out)
{
    if (FUN_005fd480(oc->Holder(), a, out))
    {
        if (!o->v31(oc))
        {
            *out = 0;
        }
        *out = (int)((float)*out * f228);
        G370PH_006E4300 *ph = oc->Holder();
        void *p = ph->Get(0x8a1e07ee);
        if (p)
        {
            G370Cv_006E4300 cv;
            cv.Ctor_007d0410();
            cv.Set_005f4620(p);
            float v = 0;
            FUN_005fd4f0(ph, 0xc910b4cf, &v);
            float t = (float)*out * cv.Out_005f4250(v) + DAT_00ab2554;
            *out = *(int *)&t + 0xb4c00000;
            cv.Free();
        }
        return true;
    }
    *out = 0;
    return false;
}
#pragma code_seg()




