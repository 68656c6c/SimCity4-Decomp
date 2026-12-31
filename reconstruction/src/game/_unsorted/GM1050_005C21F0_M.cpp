struct X { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual bool Test(int b, int c); };
struct S {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual X *Get(int a, int d, bool f);
    bool Check(int a, int b, int c, int d, bool e);
};
#pragma code_seg(".text$005C21F0")
bool S::Check(int a, int b, int c, int d, bool e)
{
    bool ok = false;
    if (e) {
        X *p = Get(a, d, true);
        if (p) {
            if (p->Test(b, c))
                ok = true;
            p->Release();
            if (ok)
                return ok;
        }
    }
    X *q = Get(a, d, false);
    if (q) {
        if (q->Test(b, c))
            ok = true;
        q->Release();
    }
    return ok;
}
#pragma code_seg()




