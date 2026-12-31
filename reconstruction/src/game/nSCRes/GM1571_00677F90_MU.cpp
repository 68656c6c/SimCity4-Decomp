void __cdecl RZSTLFree_00677F90(void *);
struct StrVec_00677F90_00677F90 { int x; };
void __cdecl DestroyRange_00676E50_00677F90(StrVec_00677F90_00677F90 *, StrVec_00677F90_00677F90 *, char *);
struct El_00677F90_00677F90 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void Done(int);
    int m1, m2, m3, m4;
};
struct ElVec_00677F90_00677F90 {
    El_00677F90_00677F90 *b, *e, *c;
    ~ElVec_00677F90_00677F90()
    {
        El_00677F90_00677F90 *last = e;
        for (El_00677F90_00677F90 *p = b; p != last; ++p)
            p->Done(0);
        if (b)
            RZSTLFree_00677F90(b);
    }
};
struct SVec_00677F90_00677F90 {
    StrVec_00677F90_00677F90 *b, *e, *c;
    ~SVec_00677F90_00677F90()
    {
        char t;
        DestroyRange_00676E50_00677F90(b, e, &t);
        if (b)
            RZSTLFree_00677F90(b);
    }
};
struct Base_00677F90_00677F90 {
    virtual void v0_00677F90();
    char *sb, *se, *sc;
    int z;
    ~Base_00677F90_00677F90()
    {
        if (sb)
            RZSTLFree_00677F90(sb);
    }
};
struct __declspec(novtable) E_00678FF0_00677F90 : Base_00677F90_00677F90 {
    ElVec_00677F90_00677F90 els;
    SVec_00677F90_00677F90 strs;
    ~E_00678FF0_00677F90();
};
#pragma code_seg(".text$00677F90")
E_00678FF0_00677F90::~E_00678FF0_00677F90()
{
}
#pragma code_seg()


