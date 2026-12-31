// flags: eh
struct SS_00683CD0_00683CD0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void c();
    virtual void Rd(void *);
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual bool Fail(); };
struct E3_00683CD0_00683CD0 { int a, b, c; };
struct VEC_00683CD0_00683CD0 { E3_00683CD0_00683CD0 *begin; void Resize_00683c40(unsigned n, E3_00683CD0_00683CD0 *z); };
struct C_00683CD0_00683CD0 {
    char pad_u1[0xc]; VEC_00683CD0_00683CD0 vec;
    bool F(SS_00683CD0_00683CD0 *s);
};
#pragma code_seg(".text$00683CD0")
bool C_00683CD0_00683CD0::F(SS_00683CD0_00683CD0 *s)
{
    unsigned n;
    s->Rd(&n);
    E3_00683CD0_00683CD0 z;
    z.a = 0;
    z.b = 0;
    z.c = 0;
    vec.Resize_00683c40(n, &z);
    for (unsigned i = 0; i < n; i++)
    {
        E3_00683CD0_00683CD0 *e = &vec.begin[i];
        s->Rd(&e->a);
        s->Rd(&e->b);
        s->Rd(&e->c);
    }
    return !s->Fail();
}
#pragma code_seg()
