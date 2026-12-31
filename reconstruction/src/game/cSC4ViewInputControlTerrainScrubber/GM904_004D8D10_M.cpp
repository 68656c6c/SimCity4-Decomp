struct G183_S_004D8D10 {
    virtual void v0();
    virtual bool Chk(int a, int b);
};
struct G183_R_004D8D10 {
    virtual void a00a(); virtual void a00b(); virtual void a01a(); virtual void a01b();
    virtual void a10a(); virtual void a10b(); virtual void a11a(); virtual void a11b();
    virtual void a20a(); virtual void a20b(); virtual void a21a(); virtual void a21b();
    virtual void a30a(); virtual void a30b(); virtual void a31a(); virtual void a31b();
    virtual void b00a(); virtual void b00b(); virtual void b01a(); virtual void b01b();
    virtual void b10a(); virtual void b10b(); virtual void b11a(); virtual void b11b();
    virtual void b20a(); virtual void b20b(); virtual void b21a(); virtual void b21b();
    virtual void b30a(); virtual void b30b(); virtual void b31a(); virtual void b31b();
    virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
    virtual void vfn_0x90(); virtual void vfn_0x94();
    virtual G183_S_004D8D10 *S();
};
struct G183_Q_004D8D10 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual G183_R_004D8D10 *R();
};
struct G183_P_004D8D10 {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual G183_Q_004D8D10 *Q();
    virtual void a00a(); virtual void a00b(); virtual void a01a(); virtual void a01b();
    virtual void a10a(); virtual void a10b(); virtual void a11a(); virtual void a11b();
    virtual void a20a(); virtual void a20b(); virtual void a21a(); virtual void a21b();
    virtual void a30a(); virtual void a30b(); virtual void a31a(); virtual void a31b();
    virtual void b00a(); virtual void b00b(); virtual void b01a(); virtual void b01b();
    virtual void b10a(); virtual void b10b(); virtual void b11a(); virtual void b11b();
    virtual void b20a(); virtual void b20b(); virtual void b21a(); virtual void b21b();
    virtual void b30a(); virtual void b30b(); virtual void b31a(); virtual void b31b();
    virtual bool Do(int a, int b, float *c, int d);
};
struct G183_T_004D8D10 {
    void Get_007F9080(int a, int b, float *x, float *y);
    void Set_007F7710(float *a);
};
extern G183_T_004D8D10 *DAT_00b43dd8;
void __cdecl FUN_007f6ab0(float *a, float *b, float *c);
struct G183_C_004D8D10 {
    char unknown_0x00[0x1c];
    G183_P_004D8D10 *p;
    char pad_0x20[0x64 - 0x20];
    bool flag;
    char pad_0x65[0x124 - 0x65];
    float f124;
    bool F(int a1, int a2, float *a3);
};
#pragma code_seg(".text$004D8D10")
bool G183_C_004D8D10::F(int a1, int a2, float *a3)
{
    bool ok = true;
    if (!flag || !p->Q()->R()->S()->Chk(0x14, 0))
    {
        if (p->Do(a1, a2, a3, 0))
        {
            return true;
        }
        ok = false;
    }
    float org[3];
    float dir[3];
    G183_T_004D8D10 * c_31 = DAT_00b43dd8;
    c_31->Get_007F9080(a1, a2, org, dir);
    org[1] = org[1] - f124;
    FUN_007f6ab0(org, dir, a3);
    c_31->Set_007F7710(a3);
    return ok;
}
#pragma code_seg()



