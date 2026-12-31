int FUN_00704630(...);
extern unsigned char DAT_00b43cec;


struct V0 { virtual int s0(); virtual int s1(); virtual int s2(); virtual int s3(); virtual int s4(); virtual int s5(); virtual int s6(); virtual int s7(); virtual int s8(); virtual int s9(); virtual int s10(); virtual int s11(); virtual int s12(); virtual int s13(); virtual int s14(); virtual int s15(); virtual int s16(); virtual int s17(); virtual int s18(); virtual int s19(); virtual int s20(); virtual int s21(); virtual int s22(); virtual int s23(); virtual int s24(); virtual int s25(); virtual int s26(); virtual int s27(); virtual int s28(); virtual int s29(); virtual int s30(); virtual int s31(); virtual int s32(); virtual int s33(); virtual int s34(); virtual int s35(); virtual int s36(); virtual int s37(); virtual int s38(); virtual int s39(); virtual int s40(); virtual int s41(); virtual int s42(); virtual int s43(); virtual int s44(); virtual int s45(); virtual int s46(); virtual int s47(); virtual int s48(); virtual int s49(); virtual int s50(); virtual int s51(); virtual int s52(); virtual int s53(); virtual int s54(); virtual int s55(); virtual int s56(); virtual int s57(); virtual int s58(); virtual int s59(); virtual int s60(); virtual int s61(); virtual int s62(); virtual int s63(); virtual int s64(); virtual int s65(); virtual int s66(); virtual int s67(); virtual int s68(); virtual int s69(); virtual int s70(); virtual int s71(); virtual int s72(); virtual int s73(); virtual int s74(); virtual int s75(); virtual int s76(); virtual int s77(); virtual int s78(); virtual int s79(); virtual int s80(); virtual int s81(); virtual int s82(); virtual int s83(); virtual int s84(); virtual int s85(); virtual int s86(); virtual int s87(); virtual int s88(); virtual int s89(); virtual int s90(); virtual int s91(); virtual int s92(); virtual int s93(); virtual int s94(); virtual int s95(); virtual int s96(); virtual int s97(); virtual int s98(); virtual int s99(); virtual int s100(); virtual int s101(); virtual int s102(); virtual int s103(); virtual int s104(); virtual int s105(); virtual int s106(); virtual int s107(); virtual int s108(); virtual int s109(); virtual int s110(); virtual int s111(); virtual int s112(); virtual int s113(); virtual int s114(); virtual int s115(); virtual int s116(); virtual int s117(); virtual int s118(); virtual int s119(); virtual int s120(); virtual int s121(); virtual int s122(); virtual int s123(); virtual int s124(); virtual int s125(); virtual int s126(); virtual int s127(); };
#define VC0(o,n) ((V0*)(o))->s##n()

struct TRect { int x0, y0, x1, y1; };
struct TCell { virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3(); virtual void c4(); virtual void c5(); virtual void c6(); virtual void c7(); virtual void c8(); virtual void c9(); virtual void c10(); virtual void c11(); virtual void c12(); virtual void c13(); virtual void c14(); virtual void c15(); virtual void c16(); virtual void c17(); virtual void c18(); virtual void c19(); virtual void c20(); virtual void c21(); virtual bool Has(int); };
struct TOcc { virtual void o0(); virtual void o1(); virtual void o2(); virtual void o3(); virtual void o4(); virtual void o5(); virtual void o6(); virtual void o7(); virtual TCell *Get(int, int, int, int); };
struct TLot { virtual void l0(); virtual void l1(); virtual void l2(); virtual void l3(); virtual void l4(); virtual void l5(); virtual void l6(); virtual void l7(); virtual void l8(); virtual void l9(); virtual void l10(); virtual void l11(); virtual void l12(); virtual void l13(); virtual void GetRect(TRect *); };
struct T704 {
    int kind; TLot *lot; int pad[12]; TRect rect; int pad2[10];
    int *c0; int pad3[2]; int *c1; int pad4[2]; int *c2; int pad5[2]; int *c3;
};
struct TTD {
    int pad[6]; int *city;
    void FUN_00704630(T704 *);
    void FindNetworks(T704 *);
};
__forceinline void TCount(TCell *c, T704 *t, int i)
{
    if (c->Has(3) || c->Has(0xb)) t->c0[i]++;
    if (c->Has(0) || c->Has(10)) t->c1[i]++;
    if (c->Has(6)) t->c2[i]++;
    if (c->Has(1)) t->c3[i]++;
}
#pragma code_seg(".text$00705040")

void TTD::FindNetworks(T704 *t)
{
    TOcc *occ = (TOcc *)VC0(*(int**)&DAT_00b43cec,40);
    FUN_00704630(t);
    TRect r;
    if (t->kind == 4)
    {
        t->lot->GetRect(&r);
    }
    else
    {
        r = t->rect;
    }
    int i;
    if (r.y0 > 0)
    {
        for (i = r.x0; i <= r.x1; i++)
        {
            int a_7 = r.y0 - 1;
            TCell *c = occ->Get(i, a_7, 0xc4b, 1);
            if (c)
            {
                TCount(c, t, 0);
            }
        }
    }
    if (r.x1 < VC0(city, 93) - 1)
    {
        for (i = r.y0; i <= r.y1; i++)
        {
            int a_17 = r.x1 + 1;
            TCell *c = occ->Get(a_17, i, 0xc4b, 1);
            if (c)
            {
                TCount(c, t, 1);
            }
        }
    }
    if (r.y1 < VC0(city, 94) - 1)
    {
        for (i = r.x0; i <= r.x1; i++)
        {
            int a_21 = r.y1 + 1;
            TCell *c = occ->Get(i, a_21, 0xc4b, 1);
            if (c)
            {
                TCount(c, t, 2);
            }
        }
    }
    if (r.x0 > 0)
    {
        for (i = r.y0; i <= r.y1; i++)
        {
            int a_38 = r.x0 - 1;
            TCell *c = occ->Get(a_38, i, 0xc4b, 1);
            if (c)
            {
                TCount(c, t, 3);
            }
        }
    }
}
#pragma code_seg()
