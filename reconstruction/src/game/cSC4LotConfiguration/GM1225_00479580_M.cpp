typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
unsigned int __fastcall FUN_00478ac0(int arg1, int _edx, int *arg2);


struct { virtual int s0(int); virtual int s1(int); virtual int s2(int); virtual int s3(int); virtual int s4(int); virtual int s5(int); virtual int s6(int); virtual int s7(int); virtual int s8(int); virtual int s9(int); virtual int s10(int); virtual int s11(int); virtual int s12(int); virtual int s13(int); virtual int s14(int); virtual int s15(int); virtual int s16(int); virtual int s17(int); virtual int s18(int); virtual int s19(int); virtual int s20(int); virtual int s21(int); virtual int s22(int); virtual int s23(int); virtual int s24(int); virtual int s25(int); virtual int s26(int); virtual int s27(int); virtual int s28(int); virtual int s29(int); virtual int s30(int); virtual int s31(int); virtual int s32(int); virtual int s33(int); virtual int s34(int); virtual int s35(int); virtual int s36(int); virtual int s37(int); virtual int s38(int); virtual int s39(int); virtual int s40(int); virtual int s41(int); virtual int s42(int); virtual int s43(int); virtual int s44(int); virtual int s45(int); virtual int s46(int); virtual int s47(int); virtual int s48(int); virtual int s49(int); virtual int s50(int); virtual int s51(int); virtual int s52(int); virtual int s53(int); virtual int s54(int); virtual int s55(int); virtual int s56(int); virtual int s57(int); virtual int s58(int); virtual int s59(int); virtual int s60(int); virtual int s61(int); virtual int s62(int); virtual int s63(int); virtual int s64(int); virtual int s65(int); virtual int s66(int); virtual int s67(int); virtual int s68(int); virtual int s69(int); virtual int s70(int); virtual int s71(int); virtual int s72(int); virtual int s73(int); virtual int s74(int); virtual int s75(int); virtual int s76(int); virtual int s77(int); virtual int s78(int); virtual int s79(int); virtual int s80(int); virtual int s81(int); virtual int s82(int); virtual int s83(int); virtual int s84(int); virtual int s85(int); virtual int s86(int); virtual int s87(int); virtual int s88(int); virtual int s89(int); virtual int s90(int); virtual int s91(int); virtual int s92(int); virtual int s93(int); virtual int s94(int); virtual int s95(int); virtual int s96(int); virtual int s97(int); virtual int s98(int); virtual int s99(int); virtual int s100(int); virtual int s101(int); virtual int s102(int); virtual int s103(int); virtual int s104(int); virtual int s105(int); virtual int s106(int); virtual int s107(int); virtual int s108(int); virtual int s109(int); virtual int s110(int); virtual int s111(int); virtual int s112(int); virtual int s113(int); virtual int s114(int); virtual int s115(int); virtual int s116(int); virtual int s117(int); virtual int s118(int); virtual int s119(int); virtual int s120(int); virtual int s121(int); virtual int s122(int); virtual int s123(int); virtual int s124(int); virtual int s125(int); virtual int s126(int); virtual int s127(int); };

struct Q47_Z { virtual int q0(); virtual void AddRef(); virtual void Release(); };
struct Q47_Rp {
    virtual char f0(int, Q47_Z **); virtual void AddRef(); virtual void Release();
};
struct Q47_Rs {
    virtual int q0(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual Q47_Rp *f7();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void f12(int);
};
struct Q47_G {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
    virtual char f3(int, int, Q47_Rs **, int, int);
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual char f13(Q47_Z *, int, int);
};
struct Q47_N { Q47_N(); char unknown_0x00[0x40]; static void *operator new(unsigned int); };
struct cSC4LotConfiguration_00479580 {
    virtual int q0(); virtual int q1(); virtual int q2();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual Q47_Rp *f7();
    bool FUN_00478ac0(Q47_Rp *);
    char Save(int a, int b);
};
#pragma code_seg(".text$00479580")
char cSC4LotConfiguration_00479580::Save(int a, int b)
{
    Q47_G *g = *(Q47_G **)0xb43ca8;
    char r = 0;
    if (g)
    {
        Q47_Rs *loc = 0;
        Q47_Rp *rep;
        if (g->f3(a, 0xa52160f5, &loc, 0, 0))
        {
            rep = ((Q47_Rs *)loc)->f7();
        }
        else
        {
            Q47_Rs *e = (Q47_Rs *)new Q47_N;
            e->AddRef();
            e->f12(a);
            rep = e->f7();
        }
        if (FUN_00478ac0(rep))
        {
            Q47_Z *z;
            if (rep->f0(0x456b8f1d, &z))
            {
                r = g->f13(z, a, b);
                z->Release();
            }
        }
        if (loc)
        {
            loc->Release();
        }
        else
        {
            rep->Release();
        }
    }
    return r;
}
#pragma code_seg()




