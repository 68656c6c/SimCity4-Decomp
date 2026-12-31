typedef unsigned int uint; typedef unsigned short ushort;
typedef unsigned long long ulonglong_004959C0; typedef long long longlong;
typedef unsigned char uchar; typedef signed char sbyte_004959C0;
typedef int code(...);
 typedef unsigned short wchar_t;
#define swi(x) ((code*)0)
#define SQRT(x) (x)
#define ROUND(x) ((longlong)(x))
#define NAN(x) ((x)!=(x))
#define LOCK() do{}while(0)
#define UNLOCK() do{}while(0)
#define in(x) 0
#define out(x,y) do{}while(0)
#define SUB11(x,o) ((uchar)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT11(x) ((uchar)(x))
#define SEXT11(x) ((sbyte_004959C0)(x))
#define SUB12(x,o) ((ushort)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT12(x) ((ushort)(x))
#define SEXT12(x) ((short)(x))
#define SUB13(x,o) ((uint)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT13(x) ((uint)(x))
#define SEXT13(x) ((int)(x))
#define SUB14(x,o) ((uint)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT14(x) ((uint)(x))
#define SEXT14(x) ((int)(x))
#define SUB15(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT15(x) ((ulonglong_004959C0)(x))
#define SEXT15(x) ((longlong)(x))
#define SUB16(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT16(x) ((ulonglong_004959C0)(x))
#define SEXT16(x) ((longlong)(x))
#define SUB17(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT17(x) ((ulonglong_004959C0)(x))
#define SEXT17(x) ((longlong)(x))
#define SUB18(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT18(x) ((ulonglong_004959C0)(x))
#define SEXT18(x) ((longlong)(x))
#define CARRY1(a,b) ((uchar)((a)+(b))<(uchar)(a))
#define SCARRY1(a,b) (0)
#define SBORROW1(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB21(x,o) ((uchar)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT21(x) ((uchar)(x))
#define SEXT21(x) ((sbyte_004959C0)(x))
#define SUB22(x,o) ((ushort)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT22(x) ((ushort)(x))
#define SEXT22(x) ((short)(x))
#define SUB23(x,o) ((uint)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT23(x) ((uint)(x))
#define SEXT23(x) ((int)(x))
#define SUB24(x,o) ((uint)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT24(x) ((uint)(x))
#define SEXT24(x) ((int)(x))
#define SUB25(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT25(x) ((ulonglong_004959C0)(x))
#define SEXT25(x) ((longlong)(x))
#define SUB26(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT26(x) ((ulonglong_004959C0)(x))
#define SEXT26(x) ((longlong)(x))
#define SUB27(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT27(x) ((ulonglong_004959C0)(x))
#define SEXT27(x) ((longlong)(x))
#define SUB28(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT28(x) ((ulonglong_004959C0)(x))
#define SEXT28(x) ((longlong)(x))
#define CARRY2(a,b) ((ushort)((a)+(b))<(ushort)(a))
#define SCARRY2(a,b) (0)
#define SBORROW2(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB31(x,o) ((uchar)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT31(x) ((uchar)(x))
#define SEXT31(x) ((sbyte_004959C0)(x))
#define SUB32(x,o) ((ushort)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT32(x) ((ushort)(x))
#define SEXT32(x) ((short)(x))
#define SUB33(x,o) ((uint)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT33(x) ((uint)(x))
#define SEXT33(x) ((int)(x))
#define SUB34(x,o) ((uint)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT34(x) ((uint)(x))
#define SEXT34(x) ((int)(x))
#define SUB35(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT35(x) ((ulonglong_004959C0)(x))
#define SEXT35(x) ((longlong)(x))
#define SUB36(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT36(x) ((ulonglong_004959C0)(x))
#define SEXT36(x) ((longlong)(x))
#define SUB37(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT37(x) ((ulonglong_004959C0)(x))
#define SEXT37(x) ((longlong)(x))
#define SUB38(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT38(x) ((ulonglong_004959C0)(x))
#define SEXT38(x) ((longlong)(x))
#define CARRY3(a,b) ((uint)((a)+(b))<(uint)(a))
#define SCARRY3(a,b) (0)
#define SBORROW3(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB41(x,o) ((uchar)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT41(x) ((uchar)(x))
#define SEXT41(x) ((sbyte_004959C0)(x))
#define SUB42(x,o) ((ushort)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT42(x) ((ushort)(x))
#define SEXT42(x) ((short)(x))
#define SUB43(x,o) ((uint)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT43(x) ((uint)(x))
#define SEXT43(x) ((int)(x))
#define SUB44(x,o) ((uint)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT44(x) ((uint)(x))
#define SEXT44(x) ((int)(x))
#define SUB45(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT45(x) ((ulonglong_004959C0)(x))
#define SEXT45(x) ((longlong)(x))
#define SUB46(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT46(x) ((ulonglong_004959C0)(x))
#define SEXT46(x) ((longlong)(x))
#define SUB47(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT47(x) ((ulonglong_004959C0)(x))
#define SEXT47(x) ((longlong)(x))
#define SUB48(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT48(x) ((ulonglong_004959C0)(x))
#define SEXT48(x) ((longlong)(x))
#define CARRY4(a,b) ((uint)((a)+(b))<(uint)(a))
#define SCARRY4(a,b) (0)
#define SBORROW4(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB51(x,o) ((uchar)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT51(x) ((uchar)(x))
#define SEXT51(x) ((sbyte_004959C0)(x))
#define SUB52(x,o) ((ushort)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT52(x) ((ushort)(x))
#define SEXT52(x) ((short)(x))
#define SUB53(x,o) ((uint)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT53(x) ((uint)(x))
#define SEXT53(x) ((int)(x))
#define SUB54(x,o) ((uint)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT54(x) ((uint)(x))
#define SEXT54(x) ((int)(x))
#define SUB55(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT55(x) ((ulonglong_004959C0)(x))
#define SEXT55(x) ((longlong)(x))
#define SUB56(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT56(x) ((ulonglong_004959C0)(x))
#define SEXT56(x) ((longlong)(x))
#define SUB57(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT57(x) ((ulonglong_004959C0)(x))
#define SEXT57(x) ((longlong)(x))
#define SUB58(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT58(x) ((ulonglong_004959C0)(x))
#define SEXT58(x) ((longlong)(x))
#define CARRY5(a,b) ((ulonglong_004959C0)((a)+(b))<(ulonglong_004959C0)(a))
#define SCARRY5(a,b) (0)
#define SBORROW5(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB61(x,o) ((uchar)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT61(x) ((uchar)(x))
#define SEXT61(x) ((sbyte_004959C0)(x))
#define SUB62(x,o) ((ushort)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT62(x) ((ushort)(x))
#define SEXT62(x) ((short)(x))
#define SUB63(x,o) ((uint)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT63(x) ((uint)(x))
#define SEXT63(x) ((int)(x))
#define SUB64(x,o) ((uint)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT64(x) ((uint)(x))
#define SEXT64(x) ((int)(x))
#define SUB65(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT65(x) ((ulonglong_004959C0)(x))
#define SEXT65(x) ((longlong)(x))
#define SUB66(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT66(x) ((ulonglong_004959C0)(x))
#define SEXT66(x) ((longlong)(x))
#define SUB67(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT67(x) ((ulonglong_004959C0)(x))
#define SEXT67(x) ((longlong)(x))
#define SUB68(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT68(x) ((ulonglong_004959C0)(x))
#define SEXT68(x) ((longlong)(x))
#define CARRY6(a,b) ((ulonglong_004959C0)((a)+(b))<(ulonglong_004959C0)(a))
#define SCARRY6(a,b) (0)
#define SBORROW6(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB71(x,o) ((uchar)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT71(x) ((uchar)(x))
#define SEXT71(x) ((sbyte_004959C0)(x))
#define SUB72(x,o) ((ushort)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT72(x) ((ushort)(x))
#define SEXT72(x) ((short)(x))
#define SUB73(x,o) ((uint)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT73(x) ((uint)(x))
#define SEXT73(x) ((int)(x))
#define SUB74(x,o) ((uint)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT74(x) ((uint)(x))
#define SEXT74(x) ((int)(x))
#define SUB75(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT75(x) ((ulonglong_004959C0)(x))
#define SEXT75(x) ((longlong)(x))
#define SUB76(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT76(x) ((ulonglong_004959C0)(x))
#define SEXT76(x) ((longlong)(x))
#define SUB77(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT77(x) ((ulonglong_004959C0)(x))
#define SEXT77(x) ((longlong)(x))
#define SUB78(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT78(x) ((ulonglong_004959C0)(x))
#define SEXT78(x) ((longlong)(x))
#define CARRY7(a,b) ((ulonglong_004959C0)((a)+(b))<(ulonglong_004959C0)(a))
#define SCARRY7(a,b) (0)
#define SBORROW7(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB81(x,o) ((uchar)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT81(x) ((uchar)(x))
#define SEXT81(x) ((sbyte_004959C0)(x))
#define SUB82(x,o) ((ushort)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT82(x) ((ushort)(x))
#define SEXT82(x) ((short)(x))
#define SUB83(x,o) ((uint)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT83(x) ((uint)(x))
#define SEXT83(x) ((int)(x))
#define SUB84(x,o) ((uint)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT84(x) ((uint)(x))
#define SEXT84(x) ((int)(x))
#define SUB85(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT85(x) ((ulonglong_004959C0)(x))
#define SEXT85(x) ((longlong)(x))
#define SUB86(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT86(x) ((ulonglong_004959C0)(x))
#define SEXT86(x) ((longlong)(x))
#define SUB87(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT87(x) ((ulonglong_004959C0)(x))
#define SEXT87(x) ((longlong)(x))
#define SUB88(x,o) ((ulonglong_004959C0)((ulonglong_004959C0)(x)>>(8*(o))))
#define ZEXT88(x) ((ulonglong_004959C0)(x))
#define SEXT88(x) ((longlong)(x))
#define CARRY8(a,b) ((ulonglong_004959C0)((a)+(b))<(ulonglong_004959C0)(a))
#define SCARRY8(a,b) (0)
#define SBORROW8(a,b) (0)
#define POPCOUNT(x) (0)

/* mac: cRZAutoRefCount<cS3DTextureBinding>::operator= (mac 0062b7c2, calls) */

#define QP_(a,b) a##b
#define QP(a,b) QP_(a,b)
#define Q1 virtual void QP(qslot,__COUNTER__)();
#define Q2 Q1 Q1
#define Q4 Q2 Q2
#define Q8 Q4 Q4
#define Q16 Q8 Q8
#define Q32 Q16 Q16
#define Q64 Q32 Q32
#define FLD_004959C0(T,p,o) (*(T*)((char*)(p)+(o)))
#define GV_004959C0(T,a) (*(T*)(a))
struct I1e_004959C0 { virtual void vfn_0x00(); virtual void f(); };
struct I2e_004959C0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void f(); };
struct I5e_004959C0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void f(unsigned, unsigned, void *); };
struct ND842_004959C0 { ND842_004959C0 *next, *prev; I2e_004959C0 *v; };
struct I3e_004959C0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual ND842_004959C0 *f(unsigned); };
struct I38e_004959C0 { Q32 Q4 Q2 virtual void f(void *, int, int, int, int); };
struct I68e_004959C0 { Q64 Q4 virtual void f(int, int, void *, int); };
I5e_004959C0 *__cdecl SSP_008793ec_004959C0();
struct SP842_004959C0 { void *p; void Dtor_00411870(); };
struct IL842_004959C0 { ND842_004959C0 *head; void Dtor_00413fe0(); };
struct R842_004959C0 { int l, t, r, b; R842_004959C0(int a, int b_, int c, int d) : l(a), t(b_), r(c), b(d) {} };
struct MM842_004959C0 { char Iter_00495360_004959C0(void *); char Hide_00491cd0_004959C0(int *r, int); void F(int, I2e_004959C0 **f); };
#pragma code_seg(".text$004959C0")
void MM842_004959C0::F(int a1, I2e_004959C0 **f)
{
    I2e_004959C0 *nf = *f;
    if (nf != FLD_004959C0(I2e_004959C0*, this, 0x58))
    {
        if (nf)
        {
            ((I1e_004959C0*)nf)->f();
        }
        if (FLD_004959C0(I2e_004959C0*, this, 0x58))
        {
            FLD_004959C0(I2e_004959C0*, this, 0x58)->f();
        }
        FLD_004959C0(I2e_004959C0*, this, 0x58) = *f;
        if (!FLD_004959C0(char, this, 0x44) && FLD_004959C0(void*, this, 0x54))
        {
            I3e_004959C0 *al = GV_004959C0(I3e_004959C0*, 0xb207e4);
            IL842_004959C0 lst;
            lst.head = 0;
            if (!al)
            {
                SP842_004959C0 sp;
                sp.p = 0;
                I5e_004959C0 *ss = SSP_008793ec_004959C0();
                if (ss)
                {
                    ss->f(0x3ae4bea3, 0x3ae4beab, &sp.p);
                }
                GV_004959C0(void*, 0xb207e4) = sp.p;
                sp.Dtor_00411870();
                al = GV_004959C0(I3e_004959C0*, 0xb207e4);
            }
            ND842_004959C0 *h = al->f(0xc);
            h->next = h;
            h->prev = h;
            lst.head = h;
            FLD_004959C0(I38e_004959C0*, this, 0x54)->f(&lst, 0, 0, FLD_004959C0(int, this, 0x5c), -1);
            ND842_004959C0 *hd;
            hd = lst.head;
            if (hd->next != hd)
            {
                ND842_004959C0 * c_84 = hd;
                FLD_004959C0(char, this, 0x50) = 1;
                for (ND842_004959C0 *n = c_84->next; n != c_84; n = n->next)
                {
                    I2e_004959C0 *o = n->v;
                    Iter_00495360_004959C0(o);
                    o->f();
                }
                FLD_004959C0(char, this, 0x50) = 0;
                R842_004959C0 r(0, 0, FLD_004959C0(int, this, 0x28) - 1, FLD_004959C0(int, this, 0x2c) - 1);
                Hide_00491cd0_004959C0(&r.l, 0);
                FLD_004959C0(I68e_004959C0*, this, 0x70)->f(0, 0, (char*)this + 0x30, 0);
            }
            lst.Dtor_00413fe0();
        }
    }
}
#pragma code_seg()


