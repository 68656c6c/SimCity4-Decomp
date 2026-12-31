struct S_00424E30_00424E30 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual int A(int x);
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void e0_00424E30();
    virtual int B(int x);
};
struct O_00424E30_00424E30 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void c0_00424E30(); virtual void c1_00424E30(); virtual void c2_00424E30();
    virtual void Do(int x);
};
#pragma code_seg(".text$00424E30")
bool __cdecl FUN_00424e30_00424E30(int a, O_00424E30_00424E30 *o, char c, S_00424E30_00424E30 *s)
{
    bool r = s->B(s->A(a)) != 0;
    if (r && !c) o->Do(1);
    return true;
}
#pragma code_seg()
