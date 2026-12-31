typedef unsigned int uint;
struct Rect_0070EC40 { int a, b, c, d; };
struct IPath_0070EC40 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void s5(int); virtual void vfn_0x18(); virtual void s7(); virtual void vfn_0x20(); virtual void s9(int); virtual void s10(int);
    virtual void vfn_0x2c(); virtual void s12(); virtual void s13(int, int); virtual void vfn_0x38(); virtual void s15(); virtual void s16(void *);
    virtual void s17(int); virtual void s18(int); virtual void s19(Rect_0070EC40); virtual void s20(Rect_0070EC40); virtual void s21(int);
};
struct IRS_0070EC40 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual Rect_0070EC40 *s5(Rect_0070EC40 *); };
struct IOcc_0070EC40 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void s14(Rect_0070EC40 *); };
struct IGrid_0070EC40 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual IOcc_0070EC40 *s6(int, int, int); };
extern IGrid_0070EC40 *DAT_00b43d08_0070EC40;
struct Trip_0070EC40 {
    char pad_u1[8]; IPath_0070EC40 *m8; IPath_0070EC40 *mc; IRS_0070EC40 *m10; char pad_0x14[0x45 - 0x14]; char m45; char pad_0x46[7]; char m4d;
    char pad_0x4e[2]; int m50; int m54;
};
struct TInfo_0070EC40 { char pad_u2[0x18]; int m18; unsigned char m1c, m1d, m1e; char m1f; short x20, z22; };
struct Sim_0070EC40 {
    char pad_u3[0x18c]; int m18c, m190, m194, m198; char pad_0x19c[0xc54 - 0x19c]; int mc54;
    char pad_0xc58[0xc78 - 0xc58]; char mc78[0x24]; char mc9c[0x24]; char mcc0[4];
    void SetupTrip(Trip_0070EC40 *, TInfo_0070EC40 *);
};
#pragma code_seg(".text$0070EC40")
void Sim_0070EC40::SetupTrip(Trip_0070EC40 *t, TInfo_0070EC40 *in)
{
    t->m8->s18(in->m18);
    if (in->m1f == 1)
    {
        t->m8->s9(3);
        int x = in->x20, z = in->z22;
        Rect_0070EC40 r;
        IOcc_0070EC40 *o;
        if (!(x < m18c || z < m190 || x > m194 || z > m198 || (o = DAT_00b43d08_0070EC40->s6(x, z, 0)) == 0))
        {
            o->s14(&r);
        }
        else
        {
            r.a = in->x20;
            r.b = in->z22;
            r.c = in->x20;
            r.d = in->z22;
        }
        t->m8->s20(r);
    }
    else
    {
        t->m8->s9(0);
        t->m8->s12();
        if ((in->m1e & 2) && !in->m1c)
        {
            t->m8->s10(7);
        }
        else
        {
            t->m8->s10(1 << in->m1c);
        }
    }
    t->m8->s21(t->m50);
    t->mc->s21(t->m50);
    {
        Rect_0070EC40 tmp;
        t->m8->s19(*t->m10->s5(&tmp));
    }
    t->m8->s7();
    t->m8->s15();
    t->m8->s16(0);
    t->m8->s17(mc54);
    unsigned char k = in->m1c;
    if (k > 2)
    {
        if (k == 3)
        {
            t->m54 = 1;
            t->m8->s5(1);
            t->m8->s13(0x30, 1);
            t->m4d = 0;
        }
    }
    else
    {
        t->m54 = 0;
        t->m4d = 1;
        if (t->m45)
        {
            t->m8->s5(4);
        }
        if (!(in->m1e & 4))
        {
            t->m8->s13(0x1cf, 0);
            t->m8->s13(3, 1);
            switch (in->m1d)
            {
                case 0:
                t->m8->s16(mc9c);
                break;
                case 1:
                t->m8->s16(mcc0);
                break;
                case 2:
                t->m8->s16(mc78);
                break;
            }
        }
        else
        {
            t->m8->s13(0x1cf, 0);
            t->m8->s13(1 << in->m1d, 1);
        }
    }
}
#pragma code_seg()






