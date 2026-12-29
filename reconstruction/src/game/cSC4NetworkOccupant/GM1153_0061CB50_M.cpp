//@@block 0061CB50
struct G118Mgr_0061CB50 { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void Reg(void *); };
G118Mgr_0061CB50 *__cdecl F602680_118();
void __cdecl F61c690_118();
extern char DAT_00b45250;
struct G118Pri_0061CB50 {
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5();
    virtual bool P6();
    virtual void p7(); virtual void p8(); virtual void p9();
    virtual void P10(int);
    virtual void P11(int);
};
struct G118Sec_0061CB50 {
    virtual void o0(); virtual void o1(); virtual void o2(); virtual void o3(); virtual void o4();
    virtual bool O5();
    virtual bool Init();
    bool Base5e8c90();
};
struct G118Occ_0061CB50 : G118Pri_0061CB50, G118Sec_0061CB50 {
    char pad_0x8[0x4c - 8];
    int f4c;
    char pad_0x50[0x13c - 0x50];
    unsigned f13c;
    bool Init();
};
#pragma code_seg(".text$0061CB50")
bool G118Occ_0061CB50::Init()
{
    if (!DAT_00b45250) F61c690_118();
    if (!O5()) {
        P11(0x2000);
        f4c = 0x1a;
        if (P6()) F602680_118()->Reg(this);
        return G118Sec_0061CB50::Base5e8c90();
    }
    if (f13c & 0x10000000) {
        f13c &= ~0x10000000u;
        P10(0x10000000);
    }
    if (f13c & 0x800000) {
        f13c &= ~0x800000u;
        P10(0x800000);
    }
    return true;
}
#pragma code_seg()





