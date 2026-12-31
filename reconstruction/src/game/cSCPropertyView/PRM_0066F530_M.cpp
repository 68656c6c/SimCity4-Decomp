typedef unsigned int uint; typedef unsigned short ushort;
typedef long long longlong;
typedef unsigned char uchar; typedef signed char sbyte;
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
#define SUB11(x,o) ((uchar)((unsigned long long)(x)>>(8*(o))))
#define ZEXT11(x) ((uchar)(x))
#define SEXT11(x) ((sbyte)(x))
#define SUB12(x,o) ((ushort)((unsigned long long)(x)>>(8*(o))))
#define ZEXT12(x) ((ushort)(x))
#define SEXT12(x) ((short)(x))
#define SUB13(x,o) ((uint)((unsigned long long)(x)>>(8*(o))))
#define ZEXT13(x) ((uint)(x))
#define SEXT13(x) ((int)(x))
#define SUB14(x,o) ((uint)((unsigned long long)(x)>>(8*(o))))
#define ZEXT14(x) ((uint)(x))
#define SEXT14(x) ((int)(x))
#define SUB15(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT15(x) ((unsigned long long)(x))
#define SEXT15(x) ((longlong)(x))
#define SUB16(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT16(x) ((unsigned long long)(x))
#define SEXT16(x) ((longlong)(x))
#define SUB17(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT17(x) ((unsigned long long)(x))
#define SEXT17(x) ((longlong)(x))
#define SUB18(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT18(x) ((unsigned long long)(x))
#define SEXT18(x) ((longlong)(x))
#define CARRY1(a,b) ((uchar)((a)+(b))<(uchar)(a))
#define SCARRY1(a,b) (0)
#define SBORROW1(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB21(x,o) ((uchar)((unsigned long long)(x)>>(8*(o))))
#define ZEXT21(x) ((uchar)(x))
#define SEXT21(x) ((sbyte)(x))
#define SUB22(x,o) ((ushort)((unsigned long long)(x)>>(8*(o))))
#define ZEXT22(x) ((ushort)(x))
#define SEXT22(x) ((short)(x))
#define SUB23(x,o) ((uint)((unsigned long long)(x)>>(8*(o))))
#define ZEXT23(x) ((uint)(x))
#define SEXT23(x) ((int)(x))
#define SUB24(x,o) ((uint)((unsigned long long)(x)>>(8*(o))))
#define ZEXT24(x) ((uint)(x))
#define SEXT24(x) ((int)(x))
#define SUB25(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT25(x) ((unsigned long long)(x))
#define SEXT25(x) ((longlong)(x))
#define SUB26(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT26(x) ((unsigned long long)(x))
#define SEXT26(x) ((longlong)(x))
#define SUB27(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT27(x) ((unsigned long long)(x))
#define SEXT27(x) ((longlong)(x))
#define SUB28(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT28(x) ((unsigned long long)(x))
#define SEXT28(x) ((longlong)(x))
#define CARRY2(a,b) ((ushort)((a)+(b))<(ushort)(a))
#define SCARRY2(a,b) (0)
#define SBORROW2(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB31(x,o) ((uchar)((unsigned long long)(x)>>(8*(o))))
#define ZEXT31(x) ((uchar)(x))
#define SEXT31(x) ((sbyte)(x))
#define SUB32(x,o) ((ushort)((unsigned long long)(x)>>(8*(o))))
#define ZEXT32(x) ((ushort)(x))
#define SEXT32(x) ((short)(x))
#define SUB33(x,o) ((uint)((unsigned long long)(x)>>(8*(o))))
#define ZEXT33(x) ((uint)(x))
#define SEXT33(x) ((int)(x))
#define SUB34(x,o) ((uint)((unsigned long long)(x)>>(8*(o))))
#define ZEXT34(x) ((uint)(x))
#define SEXT34(x) ((int)(x))
#define SUB35(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT35(x) ((unsigned long long)(x))
#define SEXT35(x) ((longlong)(x))
#define SUB36(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT36(x) ((unsigned long long)(x))
#define SEXT36(x) ((longlong)(x))
#define SUB37(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT37(x) ((unsigned long long)(x))
#define SEXT37(x) ((longlong)(x))
#define SUB38(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT38(x) ((unsigned long long)(x))
#define SEXT38(x) ((longlong)(x))
#define CARRY3(a,b) ((uint)((a)+(b))<(uint)(a))
#define SCARRY3(a,b) (0)
#define SBORROW3(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB41(x,o) ((uchar)((unsigned long long)(x)>>(8*(o))))
#define ZEXT41(x) ((uchar)(x))
#define SEXT41(x) ((sbyte)(x))
#define SUB42(x,o) ((ushort)((unsigned long long)(x)>>(8*(o))))
#define ZEXT42(x) ((ushort)(x))
#define SEXT42(x) ((short)(x))
#define SUB43(x,o) ((uint)((unsigned long long)(x)>>(8*(o))))
#define ZEXT43(x) ((uint)(x))
#define SEXT43(x) ((int)(x))
#define SUB44(x,o) ((uint)((unsigned long long)(x)>>(8*(o))))
#define ZEXT44(x) ((uint)(x))
#define SEXT44(x) ((int)(x))
#define SUB45(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT45(x) ((unsigned long long)(x))
#define SEXT45(x) ((longlong)(x))
#define SUB46(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT46(x) ((unsigned long long)(x))
#define SEXT46(x) ((longlong)(x))
#define SUB47(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT47(x) ((unsigned long long)(x))
#define SEXT47(x) ((longlong)(x))
#define SUB48(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT48(x) ((unsigned long long)(x))
#define SEXT48(x) ((longlong)(x))
#define CARRY4(a,b) ((uint)((a)+(b))<(uint)(a))
#define SCARRY4(a,b) (0)
#define SBORROW4(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB51(x,o) ((uchar)((unsigned long long)(x)>>(8*(o))))
#define ZEXT51(x) ((uchar)(x))
#define SEXT51(x) ((sbyte)(x))
#define SUB52(x,o) ((ushort)((unsigned long long)(x)>>(8*(o))))
#define ZEXT52(x) ((ushort)(x))
#define SEXT52(x) ((short)(x))
#define SUB53(x,o) ((uint)((unsigned long long)(x)>>(8*(o))))
#define ZEXT53(x) ((uint)(x))
#define SEXT53(x) ((int)(x))
#define SUB54(x,o) ((uint)((unsigned long long)(x)>>(8*(o))))
#define ZEXT54(x) ((uint)(x))
#define SEXT54(x) ((int)(x))
#define SUB55(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT55(x) ((unsigned long long)(x))
#define SEXT55(x) ((longlong)(x))
#define SUB56(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT56(x) ((unsigned long long)(x))
#define SEXT56(x) ((longlong)(x))
#define SUB57(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT57(x) ((unsigned long long)(x))
#define SEXT57(x) ((longlong)(x))
#define SUB58(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT58(x) ((unsigned long long)(x))
#define SEXT58(x) ((longlong)(x))
#define CARRY5(a,b) ((unsigned long long)((a)+(b))<(unsigned long long)(a))
#define SCARRY5(a,b) (0)
#define SBORROW5(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB61(x,o) ((uchar)((unsigned long long)(x)>>(8*(o))))
#define ZEXT61(x) ((uchar)(x))
#define SEXT61(x) ((sbyte)(x))
#define SUB62(x,o) ((ushort)((unsigned long long)(x)>>(8*(o))))
#define ZEXT62(x) ((ushort)(x))
#define SEXT62(x) ((short)(x))
#define SUB63(x,o) ((uint)((unsigned long long)(x)>>(8*(o))))
#define ZEXT63(x) ((uint)(x))
#define SEXT63(x) ((int)(x))
#define SUB64(x,o) ((uint)((unsigned long long)(x)>>(8*(o))))
#define ZEXT64(x) ((uint)(x))
#define SEXT64(x) ((int)(x))
#define SUB65(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT65(x) ((unsigned long long)(x))
#define SEXT65(x) ((longlong)(x))
#define SUB66(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT66(x) ((unsigned long long)(x))
#define SEXT66(x) ((longlong)(x))
#define SUB67(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT67(x) ((unsigned long long)(x))
#define SEXT67(x) ((longlong)(x))
#define SUB68(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT68(x) ((unsigned long long)(x))
#define SEXT68(x) ((longlong)(x))
#define CARRY6(a,b) ((unsigned long long)((a)+(b))<(unsigned long long)(a))
#define SCARRY6(a,b) (0)
#define SBORROW6(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB71(x,o) ((uchar)((unsigned long long)(x)>>(8*(o))))
#define ZEXT71(x) ((uchar)(x))
#define SEXT71(x) ((sbyte)(x))
#define SUB72(x,o) ((ushort)((unsigned long long)(x)>>(8*(o))))
#define ZEXT72(x) ((ushort)(x))
#define SEXT72(x) ((short)(x))
#define SUB73(x,o) ((uint)((unsigned long long)(x)>>(8*(o))))
#define ZEXT73(x) ((uint)(x))
#define SEXT73(x) ((int)(x))
#define SUB74(x,o) ((uint)((unsigned long long)(x)>>(8*(o))))
#define ZEXT74(x) ((uint)(x))
#define SEXT74(x) ((int)(x))
#define SUB75(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT75(x) ((unsigned long long)(x))
#define SEXT75(x) ((longlong)(x))
#define SUB76(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT76(x) ((unsigned long long)(x))
#define SEXT76(x) ((longlong)(x))
#define SUB77(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT77(x) ((unsigned long long)(x))
#define SEXT77(x) ((longlong)(x))
#define SUB78(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT78(x) ((unsigned long long)(x))
#define SEXT78(x) ((longlong)(x))
#define CARRY7(a,b) ((unsigned long long)((a)+(b))<(unsigned long long)(a))
#define SCARRY7(a,b) (0)
#define SBORROW7(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB81(x,o) ((uchar)((unsigned long long)(x)>>(8*(o))))
#define ZEXT81(x) ((uchar)(x))
#define SEXT81(x) ((sbyte)(x))
#define SUB82(x,o) ((ushort)((unsigned long long)(x)>>(8*(o))))
#define ZEXT82(x) ((ushort)(x))
#define SEXT82(x) ((short)(x))
#define SUB83(x,o) ((uint)((unsigned long long)(x)>>(8*(o))))
#define ZEXT83(x) ((uint)(x))
#define SEXT83(x) ((int)(x))
#define SUB84(x,o) ((uint)((unsigned long long)(x)>>(8*(o))))
#define ZEXT84(x) ((uint)(x))
#define SEXT84(x) ((int)(x))
#define SUB85(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT85(x) ((unsigned long long)(x))
#define SEXT85(x) ((longlong)(x))
#define SUB86(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT86(x) ((unsigned long long)(x))
#define SEXT86(x) ((longlong)(x))
#define SUB87(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT87(x) ((unsigned long long)(x))
#define SEXT87(x) ((longlong)(x))
#define SUB88(x,o) ((unsigned long long)((unsigned long long)(x)>>(8*(o))))
#define ZEXT88(x) ((unsigned long long)(x))
#define SEXT88(x) ((longlong)(x))
#define CARRY8(a,b) ((unsigned long long)((a)+(b))<(unsigned long long)(a))
#define SCARRY8(a,b) (0)
#define SBORROW8(a,b) (0)
#define POPCOUNT(x) (0)
void __fastcall FUN_0066ec80(int arg1);
uint FUN_0066de90(...);
uint FUN_0080e810(...);


#define WP_(a,b) a##b
#define WP(a,b) WP_(a,b)
#define W1 virtual void WP(wslot,__COUNTER__)();
#define W4 W1 W1 W1 W1
#define W16 W4 W4 W4 W4
struct Q66_W2 { W16 W16 W16 W16 W4 W1 virtual void f69(); virtual void f70(); };
struct Q66_Z {
    virtual char f0(int, Q66_Z **); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual unsigned f30();
};
struct Q66_Ob { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual Q66_W2 *f3(); };
struct Q66_M { Q66_Ob **FUN_0080e810(Q66_Ob **); };
struct Q66 {
    W16 W16 W1 W1
    virtual Q66_Z *f34(int);
    char pad_0x4[0xdc - 4];
    Q66_Ob **dc;
    Q66_Ob **e0;
    char pad_u1[4];
    char map[12];
    Q66_Ob *f4;
    void FUN_0066ec80(Q66_Ob *);
    void FUN_0066de90(int);
    char F(int id);
};
#pragma code_seg(".text$0066F530")
char Q66::F(int id)
{
    switch (id)
    {
        case 0x24c93019:
        FUN_0066de90(1);
        return 0;
        case 0x24c93018:
        {
            Q66_Z *q = f34(0xfa12b77f);
            if (q)
            {
                Q66_Z *z;
                if (q->f0(0x412ce496, &z))
                {
                    unsigned idx = z->f30();
                    z->Release();
                    if (idx < (unsigned)(e0 - dc))
                    {
                        if (f4)
                        {
                            f4->f3()->f70();
                        }
                        Q66_Ob ** c_54 = dc;
                        Q66_Ob *r = *((Q66_M *)map)->FUN_0080e810(c_54 + idx);
                        f4 = r;
                        if (r)
                        {
                            r->f3()->f69();
                        }
                        FUN_0066ec80(dc[idx]);
                    }
                }
            }
            FUN_0066de90(0);
        }
        break;
    }
    return 0;
}
#pragma code_seg()
