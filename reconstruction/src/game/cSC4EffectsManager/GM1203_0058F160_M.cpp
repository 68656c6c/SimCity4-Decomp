//@@block 0058F160
struct G167Str_58F160 { virtual void x0();virtual void x1();virtual void x2();virtual void x3();virtual void x4(); virtual const char *S(); };
struct G167A_58F160 { virtual void vfn_0x0();virtual void vfn_0x4();virtual void vfn_0x8(); virtual int Cnt(); virtual void z0();virtual void z1();virtual void z2();virtual void z3();virtual void z4();virtual void z5();virtual void z6();virtual void z7();virtual void z8();virtual void z9();virtual void z10();virtual void z11(); virtual G167Str_58F160 *Get(int i); };
double __cdecl G167Atof_0090FC5B(const char *s);
struct G167X_58F160 {
    char pad_0xad[0xdbc]; int mdbc; int pad2; float mdc4, mdc8, mdcc;
    void Go(bool b);
    bool F(G167A_58F160 *a);
};
#pragma code_seg(".text$0058F160")
bool G167X_58F160::F(G167A_58F160 *a)
{
    if (a->Cnt() > 1)
        mdc4 = (float)G167Atof_0090FC5B(a->Get(1)->S());
    if (a->Cnt() > 2)
        mdc8 = (float)G167Atof_0090FC5B(a->Get(2)->S());
    if (a->Cnt() > 3)
        mdcc = (float)G167Atof_0090FC5B(a->Get(3)->S());
    Go(a->Cnt() > 1 || mdbc == -1);
    return true;
}
#pragma code_seg()




