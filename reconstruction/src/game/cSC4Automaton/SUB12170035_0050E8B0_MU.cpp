#include <vector>
typedef unsigned int uint; typedef unsigned short ushort;
typedef unsigned long long ulonglong_0050E8B0; typedef long long longlong;
typedef unsigned char uchar; typedef signed char sbyte_0050E8B0;
typedef int code(...); typedef long double float10_0050E8B0;
 typedef unsigned short wchar_t;
#define halt_baddata() do{}while(0)
#define swi(x) ((code*)0)
#define SQRT(x) (x)
#define ROUND(x) ((longlong)(x))
#define NAN(x) ((x)!=(x))
#define LOCK() do{}while(0)
#define UNLOCK() do{}while(0)
#define in(x) 0
#define out(x,y) do{}while(0)
#define CONCAT11(a,b) ((ushort)(((ulonglong_0050E8B0)(a)<<8)|((ulonglong_0050E8B0)(b)&0xffULL)))
#define SUB11(x,o) ((uchar)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT11(x) ((uchar)(x))
#define SEXT11(x) ((sbyte_0050E8B0)(x))
#define CONCAT12(a,b) ((uint)(((ulonglong_0050E8B0)(a)<<16)|((ulonglong_0050E8B0)(b)&0xffffULL)))
#define SUB12(x,o) ((ushort)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT12(x) ((ushort)(x))
#define SEXT12(x) ((short)(x))
#define CONCAT13(a,b) ((uint)(((ulonglong_0050E8B0)(a)<<24)|((ulonglong_0050E8B0)(b)&0xffffffULL)))
#define SUB13(x,o) ((uint)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT13(x) ((uint)(x))
#define SEXT13(x) ((int)(x))
#define CONCAT14(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<32)|((ulonglong_0050E8B0)(b)&0xffffffffULL)))
#define SUB14(x,o) ((uint)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT14(x) ((uint)(x))
#define SEXT14(x) ((int)(x))
#define CONCAT15(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<40)|((ulonglong_0050E8B0)(b)&0xffffffffffULL)))
#define SUB15(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT15(x) ((ulonglong_0050E8B0)(x))
#define SEXT15(x) ((longlong)(x))
#define CONCAT16(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<48)|((ulonglong_0050E8B0)(b)&0xffffffffffffULL)))
#define SUB16(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT16(x) ((ulonglong_0050E8B0)(x))
#define SEXT16(x) ((longlong)(x))
#define CONCAT17(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<56)|((ulonglong_0050E8B0)(b)&0xffffffffffffffULL)))
#define SUB17(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT17(x) ((ulonglong_0050E8B0)(x))
#define SEXT17(x) ((longlong)(x))
#define CONCAT18(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<64)|((ulonglong_0050E8B0)(b)&0xffffffffffffffffULL)))
#define SUB18(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT18(x) ((ulonglong_0050E8B0)(x))
#define SEXT18(x) ((longlong)(x))
#define CARRY1(a,b) ((uchar)((a)+(b))<(uchar)(a))
#define SCARRY1(a,b) (0)
#define SBORROW1(a,b) (0)
#define POPCOUNT(x) (0)
#define CONCAT21(a,b) ((uint)(((ulonglong_0050E8B0)(a)<<8)|((ulonglong_0050E8B0)(b)&0xffULL)))
#define SUB21(x,o) ((uchar)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT21(x) ((uchar)(x))
#define SEXT21(x) ((sbyte_0050E8B0)(x))
#define CONCAT22(a,b) ((uint)(((ulonglong_0050E8B0)(a)<<16)|((ulonglong_0050E8B0)(b)&0xffffULL)))
#define SUB22(x,o) ((ushort)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT22(x) ((ushort)(x))
#define SEXT22(x) ((short)(x))
#define CONCAT23(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<24)|((ulonglong_0050E8B0)(b)&0xffffffULL)))
#define SUB23(x,o) ((uint)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT23(x) ((uint)(x))
#define SEXT23(x) ((int)(x))
#define CONCAT24(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<32)|((ulonglong_0050E8B0)(b)&0xffffffffULL)))
#define SUB24(x,o) ((uint)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT24(x) ((uint)(x))
#define SEXT24(x) ((int)(x))
#define CONCAT25(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<40)|((ulonglong_0050E8B0)(b)&0xffffffffffULL)))
#define SUB25(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT25(x) ((ulonglong_0050E8B0)(x))
#define SEXT25(x) ((longlong)(x))
#define CONCAT26(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<48)|((ulonglong_0050E8B0)(b)&0xffffffffffffULL)))
#define SUB26(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT26(x) ((ulonglong_0050E8B0)(x))
#define SEXT26(x) ((longlong)(x))
#define CONCAT27(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<56)|((ulonglong_0050E8B0)(b)&0xffffffffffffffULL)))
#define SUB27(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT27(x) ((ulonglong_0050E8B0)(x))
#define SEXT27(x) ((longlong)(x))
#define CONCAT28(a,b) ((float10_0050E8B0)(((ulonglong_0050E8B0)(a)<<64)|((ulonglong_0050E8B0)(b)&0xffffffffffffffffULL)))
#define SUB28(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT28(x) ((ulonglong_0050E8B0)(x))
#define SEXT28(x) ((longlong)(x))
#define CARRY2(a,b) ((ushort)((a)+(b))<(ushort)(a))
#define SCARRY2(a,b) (0)
#define SBORROW2(a,b) (0)
#define POPCOUNT(x) (0)
#define CONCAT31(a,b) ((uint)(((ulonglong_0050E8B0)(a)<<8)|((ulonglong_0050E8B0)(b)&0xffULL)))
#define SUB31(x,o) ((uchar)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT31(x) ((uchar)(x))
#define SEXT31(x) ((sbyte_0050E8B0)(x))
#define CONCAT32(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<16)|((ulonglong_0050E8B0)(b)&0xffffULL)))
#define SUB32(x,o) ((ushort)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT32(x) ((ushort)(x))
#define SEXT32(x) ((short)(x))
#define CONCAT33(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<24)|((ulonglong_0050E8B0)(b)&0xffffffULL)))
#define SUB33(x,o) ((uint)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT33(x) ((uint)(x))
#define SEXT33(x) ((int)(x))
#define CONCAT34(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<32)|((ulonglong_0050E8B0)(b)&0xffffffffULL)))
#define SUB34(x,o) ((uint)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT34(x) ((uint)(x))
#define SEXT34(x) ((int)(x))
#define CONCAT35(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<40)|((ulonglong_0050E8B0)(b)&0xffffffffffULL)))
#define SUB35(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT35(x) ((ulonglong_0050E8B0)(x))
#define SEXT35(x) ((longlong)(x))
#define CONCAT36(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<48)|((ulonglong_0050E8B0)(b)&0xffffffffffffULL)))
#define SUB36(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT36(x) ((ulonglong_0050E8B0)(x))
#define SEXT36(x) ((longlong)(x))
#define CONCAT37(a,b) ((float10_0050E8B0)(((ulonglong_0050E8B0)(a)<<56)|((ulonglong_0050E8B0)(b)&0xffffffffffffffULL)))
#define SUB37(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT37(x) ((ulonglong_0050E8B0)(x))
#define SEXT37(x) ((longlong)(x))
#define CONCAT38(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<64)|((ulonglong_0050E8B0)(b)&0xffffffffffffffffULL)))
#define SUB38(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT38(x) ((ulonglong_0050E8B0)(x))
#define SEXT38(x) ((longlong)(x))
#define CARRY3(a,b) ((uint)((a)+(b))<(uint)(a))
#define SCARRY3(a,b) (0)
#define SBORROW3(a,b) (0)
#define POPCOUNT(x) (0)
#define CONCAT41(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<8)|((ulonglong_0050E8B0)(b)&0xffULL)))
#define SUB41(x,o) ((uchar)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT41(x) ((uchar)(x))
#define SEXT41(x) ((sbyte_0050E8B0)(x))
#define CONCAT42(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<16)|((ulonglong_0050E8B0)(b)&0xffffULL)))
#define SUB42(x,o) ((ushort)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT42(x) ((ushort)(x))
#define SEXT42(x) ((short)(x))
#define CONCAT43(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<24)|((ulonglong_0050E8B0)(b)&0xffffffULL)))
#define SUB43(x,o) ((uint)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT43(x) ((uint)(x))
#define SEXT43(x) ((int)(x))
#define CONCAT44(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<32)|((ulonglong_0050E8B0)(b)&0xffffffffULL)))
#define SUB44(x,o) ((uint)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT44(x) ((uint)(x))
#define SEXT44(x) ((int)(x))
#define CONCAT45(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<40)|((ulonglong_0050E8B0)(b)&0xffffffffffULL)))
#define SUB45(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT45(x) ((ulonglong_0050E8B0)(x))
#define SEXT45(x) ((longlong)(x))
#define CONCAT46(a,b) ((float10_0050E8B0)(((ulonglong_0050E8B0)(a)<<48)|((ulonglong_0050E8B0)(b)&0xffffffffffffULL)))
#define SUB46(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT46(x) ((ulonglong_0050E8B0)(x))
#define SEXT46(x) ((longlong)(x))
#define CONCAT47(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<56)|((ulonglong_0050E8B0)(b)&0xffffffffffffffULL)))
#define SUB47(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT47(x) ((ulonglong_0050E8B0)(x))
#define SEXT47(x) ((longlong)(x))
#define CONCAT48(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<64)|((ulonglong_0050E8B0)(b)&0xffffffffffffffffULL)))
#define SUB48(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT48(x) ((ulonglong_0050E8B0)(x))
#define SEXT48(x) ((longlong)(x))
#define CARRY4(a,b) ((uint)((a)+(b))<(uint)(a))
#define SCARRY4(a,b) (0)
#define SBORROW4(a,b) (0)
#define POPCOUNT(x) (0)
#define CONCAT51(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<8)|((ulonglong_0050E8B0)(b)&0xffULL)))
#define SUB51(x,o) ((uchar)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT51(x) ((uchar)(x))
#define SEXT51(x) ((sbyte_0050E8B0)(x))
#define CONCAT52(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<16)|((ulonglong_0050E8B0)(b)&0xffffULL)))
#define SUB52(x,o) ((ushort)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT52(x) ((ushort)(x))
#define SEXT52(x) ((short)(x))
#define CONCAT53(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<24)|((ulonglong_0050E8B0)(b)&0xffffffULL)))
#define SUB53(x,o) ((uint)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT53(x) ((uint)(x))
#define SEXT53(x) ((int)(x))
#define CONCAT54(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<32)|((ulonglong_0050E8B0)(b)&0xffffffffULL)))
#define SUB54(x,o) ((uint)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT54(x) ((uint)(x))
#define SEXT54(x) ((int)(x))
#define CONCAT55(a,b) ((float10_0050E8B0)(((ulonglong_0050E8B0)(a)<<40)|((ulonglong_0050E8B0)(b)&0xffffffffffULL)))
#define SUB55(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT55(x) ((ulonglong_0050E8B0)(x))
#define SEXT55(x) ((longlong)(x))
#define CONCAT56(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<48)|((ulonglong_0050E8B0)(b)&0xffffffffffffULL)))
#define SUB56(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT56(x) ((ulonglong_0050E8B0)(x))
#define SEXT56(x) ((longlong)(x))
#define CONCAT57(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<56)|((ulonglong_0050E8B0)(b)&0xffffffffffffffULL)))
#define SUB57(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT57(x) ((ulonglong_0050E8B0)(x))
#define SEXT57(x) ((longlong)(x))
#define CONCAT58(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<64)|((ulonglong_0050E8B0)(b)&0xffffffffffffffffULL)))
#define SUB58(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT58(x) ((ulonglong_0050E8B0)(x))
#define SEXT58(x) ((longlong)(x))
#define CARRY5(a,b) ((ulonglong_0050E8B0)((a)+(b))<(ulonglong_0050E8B0)(a))
#define SCARRY5(a,b) (0)
#define SBORROW5(a,b) (0)
#define POPCOUNT(x) (0)
#define CONCAT61(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<8)|((ulonglong_0050E8B0)(b)&0xffULL)))
#define SUB61(x,o) ((uchar)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT61(x) ((uchar)(x))
#define SEXT61(x) ((sbyte_0050E8B0)(x))
#define CONCAT62(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<16)|((ulonglong_0050E8B0)(b)&0xffffULL)))
#define SUB62(x,o) ((ushort)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT62(x) ((ushort)(x))
#define SEXT62(x) ((short)(x))
#define CONCAT63(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<24)|((ulonglong_0050E8B0)(b)&0xffffffULL)))
#define SUB63(x,o) ((uint)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT63(x) ((uint)(x))
#define SEXT63(x) ((int)(x))
#define CONCAT64(a,b) ((float10_0050E8B0)(((ulonglong_0050E8B0)(a)<<32)|((ulonglong_0050E8B0)(b)&0xffffffffULL)))
#define SUB64(x,o) ((uint)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT64(x) ((uint)(x))
#define SEXT64(x) ((int)(x))
#define CONCAT65(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<40)|((ulonglong_0050E8B0)(b)&0xffffffffffULL)))
#define SUB65(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT65(x) ((ulonglong_0050E8B0)(x))
#define SEXT65(x) ((longlong)(x))
#define CONCAT66(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<48)|((ulonglong_0050E8B0)(b)&0xffffffffffffULL)))
#define SUB66(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT66(x) ((ulonglong_0050E8B0)(x))
#define SEXT66(x) ((longlong)(x))
#define CONCAT67(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<56)|((ulonglong_0050E8B0)(b)&0xffffffffffffffULL)))
#define SUB67(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT67(x) ((ulonglong_0050E8B0)(x))
#define SEXT67(x) ((longlong)(x))
#define CONCAT68(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<64)|((ulonglong_0050E8B0)(b)&0xffffffffffffffffULL)))
#define SUB68(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT68(x) ((ulonglong_0050E8B0)(x))
#define SEXT68(x) ((longlong)(x))
#define CARRY6(a,b) ((ulonglong_0050E8B0)((a)+(b))<(ulonglong_0050E8B0)(a))
#define SCARRY6(a,b) (0)
#define SBORROW6(a,b) (0)
#define POPCOUNT(x) (0)
#define CONCAT71(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<8)|((ulonglong_0050E8B0)(b)&0xffULL)))
#define SUB71(x,o) ((uchar)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT71(x) ((uchar)(x))
#define SEXT71(x) ((sbyte_0050E8B0)(x))
#define CONCAT72(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<16)|((ulonglong_0050E8B0)(b)&0xffffULL)))
#define SUB72(x,o) ((ushort)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT72(x) ((ushort)(x))
#define SEXT72(x) ((short)(x))
#define CONCAT73(a,b) ((float10_0050E8B0)(((ulonglong_0050E8B0)(a)<<24)|((ulonglong_0050E8B0)(b)&0xffffffULL)))
#define SUB73(x,o) ((uint)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT73(x) ((uint)(x))
#define SEXT73(x) ((int)(x))
#define CONCAT74(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<32)|((ulonglong_0050E8B0)(b)&0xffffffffULL)))
#define SUB74(x,o) ((uint)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT74(x) ((uint)(x))
#define SEXT74(x) ((int)(x))
#define CONCAT75(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<40)|((ulonglong_0050E8B0)(b)&0xffffffffffULL)))
#define SUB75(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT75(x) ((ulonglong_0050E8B0)(x))
#define SEXT75(x) ((longlong)(x))
#define CONCAT76(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<48)|((ulonglong_0050E8B0)(b)&0xffffffffffffULL)))
#define SUB76(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT76(x) ((ulonglong_0050E8B0)(x))
#define SEXT76(x) ((longlong)(x))
#define CONCAT77(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<56)|((ulonglong_0050E8B0)(b)&0xffffffffffffffULL)))
#define SUB77(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT77(x) ((ulonglong_0050E8B0)(x))
#define SEXT77(x) ((longlong)(x))
#define CONCAT78(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<64)|((ulonglong_0050E8B0)(b)&0xffffffffffffffffULL)))
#define SUB78(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT78(x) ((ulonglong_0050E8B0)(x))
#define SEXT78(x) ((longlong)(x))
#define CARRY7(a,b) ((ulonglong_0050E8B0)((a)+(b))<(ulonglong_0050E8B0)(a))
#define SCARRY7(a,b) (0)
#define SBORROW7(a,b) (0)
#define POPCOUNT(x) (0)
#define CONCAT81(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<8)|((ulonglong_0050E8B0)(b)&0xffULL)))
#define SUB81(x,o) ((uchar)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT81(x) ((uchar)(x))
#define SEXT81(x) ((sbyte_0050E8B0)(x))
#define CONCAT82(a,b) ((float10_0050E8B0)(((ulonglong_0050E8B0)(a)<<16)|((ulonglong_0050E8B0)(b)&0xffffULL)))
#define SUB82(x,o) ((ushort)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT82(x) ((ushort)(x))
#define SEXT82(x) ((short)(x))
#define CONCAT83(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<24)|((ulonglong_0050E8B0)(b)&0xffffffULL)))
#define SUB83(x,o) ((uint)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT83(x) ((uint)(x))
#define SEXT83(x) ((int)(x))
#define CONCAT84(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<32)|((ulonglong_0050E8B0)(b)&0xffffffffULL)))
#define SUB84(x,o) ((uint)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT84(x) ((uint)(x))
#define SEXT84(x) ((int)(x))
#define CONCAT85(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<40)|((ulonglong_0050E8B0)(b)&0xffffffffffULL)))
#define SUB85(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT85(x) ((ulonglong_0050E8B0)(x))
#define SEXT85(x) ((longlong)(x))
#define CONCAT86(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<48)|((ulonglong_0050E8B0)(b)&0xffffffffffffULL)))
#define SUB86(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT86(x) ((ulonglong_0050E8B0)(x))
#define SEXT86(x) ((longlong)(x))
#define CONCAT87(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<56)|((ulonglong_0050E8B0)(b)&0xffffffffffffffULL)))
#define SUB87(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT87(x) ((ulonglong_0050E8B0)(x))
#define SEXT87(x) ((longlong)(x))
#define CONCAT88(a,b) ((ulonglong_0050E8B0)(((ulonglong_0050E8B0)(a)<<64)|((ulonglong_0050E8B0)(b)&0xffffffffffffffffULL)))
#define SUB88(x,o) ((ulonglong_0050E8B0)((ulonglong_0050E8B0)(x)>>(8*(o))))
#define ZEXT88(x) ((ulonglong_0050E8B0)(x))
#define SEXT88(x) ((longlong)(x))
#define CARRY8(a,b) ((ulonglong_0050E8B0)((a)+(b))<(ulonglong_0050E8B0)(a))
#define SCARRY8(a,b) (0)
#define SBORROW8(a,b) (0)
#define POPCOUNT(x) (0)
void __fastcall FUN_0050da30(int self, int _edx, unsigned int *param_2);
uint FUN_005094a0_0050E8B0(...);

uint FUN_007f66a0(...);

#define VZP_(a,b) a##b
#define VZP(a,b) VZP_(a,b)
#define VZ1 virtual void VZP(vz972_,__COUNTER__)();
#define VZ4 VZ1 VZ1 VZ1 VZ1
#define VZ16 VZ4 VZ4 VZ4 VZ4
#define VZ64 VZ16 VZ16 VZ16 VZ16
extern unsigned char DAT_00b43dd8_0050E8B0;
struct PH972h_0050E8B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual int S6_0050E8B0(); };
struct Inst972h_0050E8B0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void S4(PH972h_0050E8B0 *);
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void S8(float *);
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34();
    virtual void S14(int); };
struct Model972h_0050E8B0 { virtual Inst972h_0050E8B0 *Get();
    virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void S8(int, int);
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44();
    virtual void S18(int, int); };
struct Key972h_0050E8B0 { int a; int b; int c; Key972h_0050E8B0(const Key972h_0050E8B0& o) : a(o.a), b(o.b), c(o.c) {} };
struct VK972h_0050E8B0 { Key972h_0050E8B0 *b; Key972h_0050E8B0 *e; Key972h_0050E8B0 *c; bool empty() const { return b == e; } void FUN_0050da30(void *); };
typedef std::vector<Model972h_0050E8B0 *> VU972h_0050E8B0;
typedef std::vector<unsigned> VUI972h_0050E8B0;
char FUN_007fede0_0050E8B0(const Key972h_0050E8B0 *, Model972h_0050E8B0 **);
char FUN_005ff510_0050E8B0(int, unsigned, VUI972h_0050E8B0 *);
struct VBr972h_0050E8B0 { virtual void a(); virtual void b(); virtual void Release(); };
struct Lay972h_0050E8B0 : virtual VBr972h_0050E8B0 { virtual void own(); };
struct Vw972h_0050E8B0 { void FUN_007f66a0(int *, int *); };
struct AuB972h_0050E8B0 {
    VZ64 VZ16 VZ1 VZ1 VZ1 virtual void S83_0050E8B0(int);
    VZ4 VZ4 VZ4 VZ1 VZ1 VZ1 virtual void S99_0050E8B0(unsigned, Lay972h_0050E8B0 **);
    VZ4 VZ1 VZ1 virtual void S106_0050E8B0();
};
struct cSC4Automaton_0050E8B0 : AuB972h_0050E8B0, PH972h_0050E8B0 {
    char p8[0x74]; float m7c; char p80[0x40]; VK972h_0050E8B0 mc0; char pcc[0x44]; VU972h_0050E8B0 m110; char m11c[8]; int m124;
    void FUN_005094a0_0050E8B0(Inst972h_0050E8B0 *);
    char LoadModels();
};
#pragma code_seg(".text$0050E8B0")
char cSC4Automaton_0050E8B0::LoadModels()
{
    int za;
    char ok = 0;
    Model972h_0050E8B0 *model = 0;
    if (m110.empty())
    {
        if (mc0.empty() && m124 != 0)
        {
            mc0.FUN_0050da30(m11c);
        }
        for (Key972h_0050E8B0 *k = mc0.b; k != mc0.e; k++)
        {
            Key972h_0050E8B0 key = *k;
            if (!FUN_007fede0_0050E8B0(&key, &model))
            {
                return 0;
            }
            m110.push_back(model);
            Inst972h_0050E8B0 *inst = model->Get();
            if (k == mc0.b)
            {
                float bb[6];
                bb[0] = 1.0f;
                bb[1] = 1.0f;
                bb[2] = 1.0f;
                bb[3] = 0.0f;
                bb[4] = 0.0f;
                bb[5] = 0.0f;
                inst->S8(bb);
                m7c = (bb[5] - bb[2]) * 0.5f;
                if (m7c > 32.0f)
                {
                    m7c = 32.0f;
                }
            }
            model->S18(1, 0);
            FUN_005094a0_0050E8B0(inst);
            PH972h_0050E8B0 *ph = this;
            inst->S4(ph);
            inst->S14(3);
            int zb;
            (*(Vw972h_0050E8B0 **)&DAT_00b43dd8_0050E8B0)->FUN_007f66a0(&za, &zb);
            model->S8(za, zb);
            ok = 1;
        }
        VUI972h_0050E8B0 v;
        if (FUN_005ff510_0050E8B0(S6_0050E8B0(), 0xcc21420d, &v))
        {
            unsigned *end = v.end();
            unsigned *it = v.begin();
            while (it != end)
            {
                unsigned x = *it;
                if (x > 0 && x < 4)
                {
                    Lay972h_0050E8B0 *o = 0;
                    S99_0050E8B0(x, &o);
                    if (o)
                    {
                        o->Release();
                    }
                }
                it++;
            }
        }

    }
    S83_0050E8B0(0);
    S106_0050E8B0();
    return ok;
}
#pragma code_seg()
