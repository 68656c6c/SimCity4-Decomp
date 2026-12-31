struct C3_005F2830 { char pad_u1[0x39c]; char m39c; };
struct C38_005F2830 { char pad_u2[0xc]; C3_005F2830 *m0c; };
struct Ctx_005F2830 {
    char pad_u3[4]; int m4; char pad_u4[0x30]; C38_005F2830 *m38;
    void FUN_007d3400(void *);
    void FUN_007d4420(int);
    void FUN_007d2a20(float);
    void FUN_007d4530(void *);
    void FUN_007d4070(int, int);
    void FUN_007d2990(int, int, int, void *);
    void FUN_007d2a30();
};
struct Prim_005F2830 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual int s12(); void FUN_005f20a0(); };
struct Pyl_005F2830 { int F(Ctx_005F2830 *c, bool f); };

#pragma code_seg(".text$005F2830")
int Pyl_005F2830::F(Ctx_005F2830 *c, bool f)
{
    if (f)
        return 1;
    bool b = true;
    int r = 1;
    if (c->m38->m0c->m39c)
        return 1;
    char *t = (char *)this;
    Prim_005F2830 *pr = (Prim_005F2830 *)(t - 0x1c8);
    if (pr->s12() == 1 || pr->s12() == 4 || *(short *)(t - 0x7c) == 0 || *(int *)(t - 0x154) == 4)
    {
        b = false;
    }
    if (c->m4 == 0)
    {
        if (*(char *)(t - 0x160))
        {
            pr->FUN_005f20a0();
        }
        c->FUN_007d3400(t - 0x14c);
        c->FUN_007d4420(0);
        c->FUN_007d2a20(0.4f);
        c->FUN_007d4530(t - 0x8c);
        c->FUN_007d4070(*(int *)(t - 0x80), 0);
        c->FUN_007d2990(6, 2, 4, t - 0xe4);
        c->FUN_007d2a30();
        r = 2;
    }
    else if (c->m4 == 1)
    {
        c->FUN_007d3400(t - 0x14c);
        c->FUN_007d4420(0);
        c->FUN_007d2a30();
        c->FUN_007d4530(t - 0x94);
        c->FUN_007d4070(*(int *)(t - 0x80), 0);
        c->FUN_007d2990(6, 2, 4, t - 0xe4);
        if (b)
        {
            c->FUN_007d4070(*(int *)(t - 0x78), 0);
            c->FUN_007d2990(6, 2, 4, t - 0x74);
        }
        r = 1;
    }
    return r;
}

#pragma code_seg()
