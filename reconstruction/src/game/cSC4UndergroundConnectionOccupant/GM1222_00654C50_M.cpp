#include "SC4LoadSave.h"
#include "cIGZOStream.h"
#include "cSC4PowerPoleOccupant.h"

bool __fastcall FUN_00654c50(int arg1, int _edx, int *arg2);
int FUN_005d99a0(...);
int FUN_0065b070(...);


struct V0 { virtual int s0(); virtual int s1(); virtual int s2(); virtual int s3(); virtual int s4(); virtual int s5(); virtual int s6(); virtual int s7(); virtual int s8(); virtual int s9(); virtual int s10(); virtual int s11(); virtual int s12(); virtual int s13(); virtual int s14(); virtual int s15(); virtual int s16(); virtual int s17(); virtual int s18(); virtual int s19(); virtual int s20(); virtual int s21(); virtual int s22(); virtual int s23(); virtual int s24(); virtual int s25(); virtual int s26(); virtual int s27(); virtual int s28(); virtual int s29(); virtual int s30(); virtual int s31(); virtual int s32(); virtual int s33(); virtual int s34(); virtual int s35(); virtual int s36(); virtual int s37(); virtual int s38(); virtual int s39(); virtual int s40(); virtual int s41(); virtual int s42(); virtual int s43(); virtual int s44(); virtual int s45(); virtual int s46(); virtual int s47(); virtual int s48(); virtual int s49(); virtual int s50(); virtual int s51(); virtual int s52(); virtual int s53(); virtual int s54(); virtual int s55(); virtual int s56(); virtual int s57(); virtual int s58(); virtual int s59(); virtual int s60(); virtual int s61(); virtual int s62(); virtual int s63(); virtual int s64(); virtual int s65(); virtual int s66(); virtual int s67(); virtual int s68(); virtual int s69(); virtual int s70(); virtual int s71(); virtual int s72(); virtual int s73(); virtual int s74(); virtual int s75(); virtual int s76(); virtual int s77(); virtual int s78(); virtual int s79(); virtual int s80(); virtual int s81(); virtual int s82(); virtual int s83(); virtual int s84(); virtual int s85(); virtual int s86(); virtual int s87(); virtual int s88(); virtual int s89(); virtual int s90(); virtual int s91(); virtual int s92(); virtual int s93(); virtual int s94(); virtual int s95(); virtual int s96(); virtual int s97(); virtual int s98(); virtual int s99(); virtual int s100(); virtual int s101(); virtual int s102(); virtual int s103(); virtual int s104(); virtual int s105(); virtual int s106(); virtual int s107(); virtual int s108(); virtual int s109(); virtual int s110(); virtual int s111(); virtual int s112(); virtual int s113(); virtual int s114(); virtual int s115(); virtual int s116(); virtual int s117(); virtual int s118(); virtual int s119(); virtual int s120(); virtual int s121(); virtual int s122(); virtual int s123(); virtual int s124(); virtual int s125(); virtual int s126(); virtual int s127(); };
struct V1 { virtual int s0(int); virtual int s1(int); virtual int s2(int); virtual int s3(int); virtual int s4(int); virtual int s5(int); virtual int s6(int); virtual int s7(int); virtual int s8(int); virtual int s9(int); virtual int s10(int); virtual int s11(int); virtual int s12(int); virtual int s13(int); virtual int s14(int); virtual int s15(int); virtual int s16(int); virtual int s17(int); virtual int s18(int); virtual int s19(int); virtual int s20(int); virtual int s21(int); virtual int s22(int); virtual int s23(int); virtual int s24(int); virtual int s25(int); virtual int s26(int); virtual int s27(int); virtual int s28(int); virtual int s29(int); virtual int s30(int); virtual int s31(int); virtual int s32(int); virtual int s33(int); virtual int s34(int); virtual int s35(int); virtual int s36(int); virtual int s37(int); virtual int s38(int); virtual int s39(int); virtual int s40(int); virtual int s41(int); virtual int s42(int); virtual int s43(int); virtual int s44(int); virtual int s45(int); virtual int s46(int); virtual int s47(int); virtual int s48(int); virtual int s49(int); virtual int s50(int); virtual int s51(int); virtual int s52(int); virtual int s53(int); virtual int s54(int); virtual int s55(int); virtual int s56(int); virtual int s57(int); virtual int s58(int); virtual int s59(int); virtual int s60(int); virtual int s61(int); virtual int s62(int); virtual int s63(int); virtual int s64(int); virtual int s65(int); virtual int s66(int); virtual int s67(int); virtual int s68(int); virtual int s69(int); virtual int s70(int); virtual int s71(int); virtual int s72(int); virtual int s73(int); virtual int s74(int); virtual int s75(int); virtual int s76(int); virtual int s77(int); virtual int s78(int); virtual int s79(int); virtual int s80(int); virtual int s81(int); virtual int s82(int); virtual int s83(int); virtual int s84(int); virtual int s85(int); virtual int s86(int); virtual int s87(int); virtual int s88(int); virtual int s89(int); virtual int s90(int); virtual int s91(int); virtual int s92(int); virtual int s93(int); virtual int s94(int); virtual int s95(int); virtual int s96(int); virtual int s97(int); virtual int s98(int); virtual int s99(int); virtual int s100(int); virtual int s101(int); virtual int s102(int); virtual int s103(int); virtual int s104(int); virtual int s105(int); virtual int s106(int); virtual int s107(int); virtual int s108(int); virtual int s109(int); virtual int s110(int); virtual int s111(int); virtual int s112(int); virtual int s113(int); virtual int s114(int); virtual int s115(int); virtual int s116(int); virtual int s117(int); virtual int s118(int); virtual int s119(int); virtual int s120(int); virtual int s121(int); virtual int s122(int); virtual int s123(int); virtual int s124(int); virtual int s125(int); virtual int s126(int); virtual int s127(int); };
#define VC0(o,n) ((V0*)(o))->s##n()
#define VC1(o,n,a0) ((V1*)(o))->s##n((int)(a0))

struct Occ654C50 { char Write(int*); };
int __cdecl Shl654C50(int*, unsigned char);
#pragma code_seg(".text$0065B070")
static void WriteVec654C50(cIGZOStream *stream, std::vector<sVF_V3F_C4UB_T2F> &vertices)
{
    unsigned int n = vertices.size();
    stream->SetUint32(n);
    for (unsigned int i = 0; i < n; i++)
    {
        stream->SetFloat32(vertices[i].x);
        stream->SetFloat32(vertices[i].y);
        stream->SetFloat32(vertices[i].z);
        stream->SetFloat32(vertices[i].u);
        stream->SetFloat32(vertices[i].v);
        stream->SetUint8(vertices[i].red);
        stream->SetUint8(vertices[i].green);
        stream->SetUint8(vertices[i].blue);
        stream->SetUint8(vertices[i].alpha);
    }
}
#pragma code_seg()
#define WV654(off) WriteVec654C50((cIGZOStream *)arg2, *(std::vector<sVF_V3F_C4UB_T2F> *)(arg1 + (off)))
#pragma code_seg(".text$00654C50")
bool __fastcall FUN_00654c50(int arg1, int _edx, int *arg2)
{
    char cVar1;
    int i2;
    unsigned int *pu3;
    VC1(arg2,7,2);
    cVar1 = ((Occ654C50*)arg1)->Write(arg2);
    if (cVar1 != '\0')
    {
        VC1(arg2,9,*(unsigned int *)(arg1 + 100));
        WV654(0x68);
        WV654(0x74);
        WV654(0x80);
        WV654(0x8c);
        WV654(0x9c);
        WV654(0xa8);
        WV654(0xb8);
        VC1(arg2,8,*(unsigned int *)(arg1 + 0x14c));
        VC1(arg2,8,*(unsigned int *)(arg1 + 0x150));
        pu3 = (unsigned int *)(arg1 + 0x15c);
        i2 = 4;
        do
        {
            VC1(arg2,12,*pu3);
            pu3 = pu3 + 1;
            i2 = i2 + -1;
        }
        while (i2 != 0);
        VC1(arg2,12,*(unsigned int *)(arg1 + 0x16c));
        VC1(arg2,8,*(unsigned int *)(arg1 + 0x174));
        Shl654C50(arg2,*(unsigned char *)(arg1 + 0x178));
        if (*(int *)(arg1 + 0xc4) != 0)
        {
            i2 = *(int *)(arg1 + 0xc4) + 8;
        }
        else
        {
            i2 = 0;
        }
        FUN_005d99a0(arg2,i2);
        if (*(int *)(arg1 + 200) != 0)
        {
            i2 = *(int *)(arg1 + 200) + 4;
        }
        else
        {
            i2 = 0;
        }
        FUN_005d99a0(arg2,i2);
        VC1(arg2,9,*(unsigned int *)(arg1 + 0x23c));
        pu3 = (unsigned int *)(arg1 + 0x22c);
        i2 = 3;
        do
        {
            i2 = i2 + -1;
            VC1(arg2,12,*pu3);
            pu3 = pu3 + 1;
        }
        while (i2 != 0);
    }
    cVar1 = VC0(arg2,18);
    return cVar1 == '\0';
}
#pragma code_seg()

cIGZOStream &operator<<(cIGZOStream &stream, const cS3DTransform &transform);   // 0x005DA8C0, our name
#pragma code_seg()
#pragma code_seg(".text$0064B010")
bool cSC4PowerPoleOccupant::Write(cIGZOStream &stream)
{
    stream.SetUint16(5);
    if (cSC4Occupant::Write(stream))
    {
        stream << transform;
        stream.SetFloat32(position.x);
        stream.SetFloat32(position.y);
        stream.SetFloat32(position.z);
        stream.SetUint32(connections.size());
        for (unsigned i = 0; i < connections.size(); i++)
        {
            SC4WriteGZSerializable(stream, static_cast<cIGZSerializable *>(connections[i].pole));
            stream.SetUint32(connections[i].lineOccupants.size());
            for (std::list<cSC4PowerLineOccupant *>::iterator it = connections[i].lineOccupants.begin(); it != connections[i].lineOccupants.end(); ++it)
                SC4WriteGZSerializable(stream, static_cast<cIGZSerializable *>(*it));
            stream << connections[i].lineOccupantsInserted;
            stream << connections[i].ownsWires;
            stream.SetSint32(connections[i].cellX);
            stream.SetSint32(connections[i].cellZ);
            unsigned j, k;
            stream.SetUint32(connections[i].wires.size());
            for (j = 0; j < connections[i].wires.size(); j++)
            {
                stream.SetUint32(connections[i].wires[j].size());
                for (k = 0; k < connections[i].wires[j].size(); k++)
                    stream << connections[i].wires[j][k];
            }
            stream.SetUint32(connections[i].waterWires.size());
            for (j = 0; j < connections[i].waterWires.size(); j++)
            {
                stream.SetUint32(connections[i].waterWires[j].size());
                for (k = 0; k < connections[i].waterWires[j].size(); k++)
                    stream << connections[i].waterWires[j][k];
            }
        }
        stream.SetUint32(directions);
        stream.SetSint32(rotation);
        stream.SetSint32(zoom);
        stream.SetSint32(cellX);
        stream.SetSint32(cellZ);
        for (unsigned point = 0; point < 4; point++)
            stream << connectionPoints[point];
        WriteVec654C50(&stream, floorVertices);
        WriteVec654C50(&stream, walls[0]);
        WriteVec654C50(&stream, walls[1]);
        stream.SetFloat32(baseHeight);
        stream << field_0x110;
        stream.SetUint8(drawAttributes.flags);
        stream.SetUint8(drawAttributes.highlight);
        stream.SetFloat32(drawAttributes.opacity);
        stream.SetUint8(distressed);
    }
    return !stream.GetError();
}
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
struct Base61A190_0065B140 { char Write(int*); };
struct St65B140_0065B140 { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(unsigned char); virtual void s6(); virtual void s7(int); virtual void s8(int);
    virtual void s9(unsigned int); virtual void s10(); virtual void s11(); virtual void s12(int);
    virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual char s18(); };
int __cdecl F5DA6E0_65B140_0065B140(St65B140_0065B140*, void*);
int __cdecl F5D9FD0_65B140_0065B140(St65B140_0065B140*, unsigned char);
#define WV65B(off) WriteVec654C50((cIGZOStream *)s, *(std::vector<sVF_V3F_C4UB_T2F> *)(p + (off)))
#pragma code_seg(".text$0065B140")
bool __fastcall FUN_0065b070(int arg1, int _edx, int *arg2)
{
    char *p = (char *)arg1;
    St65B140_0065B140 *s = (St65B140_0065B140 *)arg2;
    s->s7(3);
    if (((Base61A190_0065B140 *)p)->Write(arg2))
    {
        s->s5(*(unsigned char *)(p + 0x48));
        s->s5(*(unsigned char *)(p + 0x49));
        s->s12(*(int *)(p + 0x58));
        s->s9(*(unsigned int *)(p + 0x174));
        WV65B(0x178);
        WV65B(0x184);
        WV65B(0x190);
        WV65B(0x19c);
        WV65B(0x1ac);
        WV65B(0x1b8);
        F5DA6E0_65B140_0065B140(s, p + 500);
        s->s8(*(int *)(p + 0x234));
        s->s8(*(int *)(p + 0x238));
        F5D9FD0_65B140_0065B140(s, *(unsigned char *)(p + 0x240));
        F5D9FD0_65B140_0065B140(s, *(unsigned char *)(p + 0x241));
        F5D9FD0_65B140_0065B140(s, *(unsigned char *)(p + 0x242));
        int *q = (int *)(p + 0x244);
        int n = 4;
        do
        {
            s->s12(*q);
            q++;
        }
        while (--n);
        s->s12(*(int *)(p + 0x254));
        s->s9(*(unsigned int *)(p + 0x25c));
        s->s9(*(unsigned int *)(p + 0x260));
    }
    return s->s18() == 0;
}
#pragma code_seg()
