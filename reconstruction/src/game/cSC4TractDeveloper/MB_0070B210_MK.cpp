typedef unsigned int uint; typedef unsigned short ushort;
typedef long long longlong;
typedef int code(...); typedef int bool32;
typedef unsigned int uint32_t; typedef int int32_t;
 typedef unsigned short wchar_t; typedef unsigned int size_t; extern uint ExceptionList;
typedef struct _iobuf FILE; typedef int BOOL; typedef struct _tiddata *_ptiddata;
extern unsigned char DAT_00b43cec;
extern int *DAT_00b4afcc;
extern int *DAT_00b4afd0;
extern uint _auStack_c0;


struct V0 { virtual int s0(); virtual int s1(); virtual int s2(); virtual int s3(); virtual int s4(); virtual int s5(); virtual int s6(); virtual int s7(); virtual int s8(); virtual int s9(); virtual int s10(); virtual int s11(); virtual int s12(); virtual int s13(); virtual int s14(); virtual int s15(); virtual int s16(); virtual int s17(); virtual int s18(); virtual int s19(); virtual int s20(); virtual int s21(); virtual int s22(); virtual int s23(); virtual int s24(); virtual int s25(); virtual int s26(); virtual int s27(); virtual int s28(); virtual int s29(); virtual int s30(); virtual int s31(); virtual int s32(); virtual int s33(); virtual int s34(); virtual int s35(); virtual int s36(); virtual int s37(); virtual int s38(); virtual int s39(); virtual int s40(); virtual int s41(); virtual int s42(); virtual int s43(); virtual int s44(); virtual int s45(); virtual int s46(); virtual int s47(); virtual int s48(); virtual int s49(); virtual int s50(); virtual int s51(); virtual int s52(); virtual int s53(); virtual int s54(); virtual int s55(); virtual int s56(); virtual int s57(); virtual int s58(); virtual int s59(); virtual int s60(); virtual int s61(); virtual int s62(); virtual int s63(); virtual int s64(); virtual int s65(); virtual int s66(); virtual int s67(); virtual int s68(); virtual int s69(); virtual int s70(); virtual int s71(); virtual int s72(); virtual int s73(); virtual int s74(); virtual int s75(); virtual int s76(); virtual int s77(); virtual int s78(); virtual int s79(); virtual int s80(); virtual int s81(); virtual int s82(); virtual int s83(); virtual int s84(); virtual int s85(); virtual int s86(); virtual int s87(); virtual int s88(); virtual int s89(); virtual int s90(); virtual int s91(); virtual int s92(); virtual int s93(); virtual int s94(); virtual int s95(); virtual int s96(); virtual int s97(); virtual int s98(); virtual int s99(); virtual int s100(); virtual int s101(); virtual int s102(); virtual int s103(); virtual int s104(); virtual int s105(); virtual int s106(); virtual int s107(); virtual int s108(); virtual int s109(); virtual int s110(); virtual int s111(); virtual int s112(); virtual int s113(); virtual int s114(); virtual int s115(); virtual int s116(); virtual int s117(); virtual int s118(); virtual int s119(); virtual int s120(); virtual int s121(); virtual int s122(); virtual int s123(); virtual int s124(); virtual int s125(); virtual int s126(); virtual int s127(); };
struct V1 { virtual int s0(int); virtual int s1(int); virtual int s2(int); virtual int s3(int); virtual int s4(int); virtual int s5(int); virtual int s6(int); virtual int s7(int); virtual int s8(int); virtual int s9(int); virtual int s10(int); virtual int s11(int); virtual int s12(int); virtual int s13(int); virtual int s14(int); virtual int s15(int); virtual int s16(int); virtual int s17(int); virtual int s18(int); virtual int s19(int); virtual int s20(int); virtual int s21(int); virtual int s22(int); virtual int s23(int); virtual int s24(int); virtual int s25(int); virtual int s26(int); virtual int s27(int); virtual int s28(int); virtual int s29(int); virtual int s30(int); virtual int s31(int); virtual int s32(int); virtual int s33(int); virtual int s34(int); virtual int s35(int); virtual int s36(int); virtual int s37(int); virtual int s38(int); virtual int s39(int); virtual int s40(int); virtual int s41(int); virtual int s42(int); virtual int s43(int); virtual int s44(int); virtual int s45(int); virtual int s46(int); virtual int s47(int); virtual int s48(int); virtual int s49(int); virtual int s50(int); virtual int s51(int); virtual int s52(int); virtual int s53(int); virtual int s54(int); virtual int s55(int); virtual int s56(int); virtual int s57(int); virtual int s58(int); virtual int s59(int); virtual int s60(int); virtual int s61(int); virtual int s62(int); virtual int s63(int); virtual int s64(int); virtual int s65(int); virtual int s66(int); virtual int s67(int); virtual int s68(int); virtual int s69(int); virtual int s70(int); virtual int s71(int); virtual int s72(int); virtual int s73(int); virtual int s74(int); virtual int s75(int); virtual int s76(int); virtual int s77(int); virtual int s78(int); virtual int s79(int); virtual int s80(int); virtual int s81(int); virtual int s82(int); virtual int s83(int); virtual int s84(int); virtual int s85(int); virtual int s86(int); virtual int s87(int); virtual int s88(int); virtual int s89(int); virtual int s90(int); virtual int s91(int); virtual int s92(int); virtual int s93(int); virtual int s94(int); virtual int s95(int); virtual int s96(int); virtual int s97(int); virtual int s98(int); virtual int s99(int); virtual int s100(int); virtual int s101(int); virtual int s102(int); virtual int s103(int); virtual int s104(int); virtual int s105(int); virtual int s106(int); virtual int s107(int); virtual int s108(int); virtual int s109(int); virtual int s110(int); virtual int s111(int); virtual int s112(int); virtual int s113(int); virtual int s114(int); virtual int s115(int); virtual int s116(int); virtual int s117(int); virtual int s118(int); virtual int s119(int); virtual int s120(int); virtual int s121(int); virtual int s122(int); virtual int s123(int); virtual int s124(int); virtual int s125(int); virtual int s126(int); virtual int s127(int); };
#define VC0(o,n) ((V0*)(o))->s##n()
#define VC1(o,n,a0) ((V1*)(o))->s##n((int)(a0))

struct Map7 { int *head; int size; void Erase(int root); };
struct El7 { void Dtor(); };
struct T7 { void Reset(); };
extern "C" void *__cdecl memmove_9eeb70(void *, const void *, unsigned);
__forceinline char *Erase7(int base, char *first, char *last)
{
    char *end = *(char **)(base + 0xe8);
    if (last == end)
    {
        return first;
    }
    unsigned n = end - last;
    return (char *)memmove_9eeb70(first, last, n) + n;
}
#define REL7(field) if (field != 0) { VC0(field,2); field = 0; }
class cSC4TractDeveloper_0070B210
{
public:
  char Shutdown();

  char unknown_0x000[0x4];
  void *unknown_0x004;
  char unknown_0x008[0x4];
  bool initialized;
  char unknown_0x00d[0x7];
  int *unknown_0x014;
  int *unknown_0x018;
  int *unknown_0x01c;
  int *unknown_0x020;
  int *unknown_0x024;
  int *unknown_0x028;
  int *unknown_0x02c;
  int *unknown_0x030;
  int *unknown_0x034;
  int *unknown_0x038;
  int *unknown_0x03c;
  char unknown_0x040[0xa4];
  El7 **elements;
  El7 **elementsEnd;
  char unknown_0x0ec[0x44];
  unsigned int unknown_0x130;
};

#pragma code_seg(".text$0070B210")
char cSC4TractDeveloper_0070B210::Shutdown()
{
    // KEEP-WORSE
    if (initialized)
    {
        initialized = false;
        REL7(unknown_0x014)
        int *pi4 = (int *)VC0(*(uint**)&DAT_00b43cec,50);
        VC1(pi4,20,&unknown_0x004);
        REL7(unknown_0x018)
        REL7(unknown_0x01c)
        REL7(unknown_0x020)
        REL7(unknown_0x028)
        if (unknown_0x024 != 0)
        {
            Map7 *m = (Map7 *)(&unknown_0x130);
            int *head = m->head;
            int *node = (int *)head[2];
            while (node != head)
            {
                int v = node[6];
                VC1(unknown_0x024,19,v);
                operator delete((void *)v);
                int *n2 = node;
                if ((int *)n2[3] != 0)
                {
                    n2 = (int *)n2[3];
                    while ((int *)n2[2] != 0)
                    {
                        n2 = (int *)n2[2];
                    }
                }
                else
                {
                    int *par = (int *)node[1];
                    while (n2 == (int *)par[3])
                    {
                        n2 = par;
                        par = (int *)par[1];
                    }
                    if ((int *)n2[3] != par)
                    {
                        n2 = par;
                    }
                }
                node = n2;
            }
            if (m->size != 0)
            {
                m->Erase(m->head[1]);
                m->head[2] = (int)m->head;
                m->head[1] = 0;
                m->head[3] = (int)m->head;
                m->size = 0;
            }
            VC0(unknown_0x024,2);
            unknown_0x024 = 0;
        }
        REL7(unknown_0x02c)
        REL7(unknown_0x030)
        REL7(unknown_0x034)
        REL7(unknown_0x038)
        REL7(unknown_0x03c)
        reinterpret_cast<T7 *>(this)->Reset();
        El7 **it = elements;
        if (it != elementsEnd)
        {
            do
            {
                El7 *e = *it;
                if (e != 0)
                {
                    e->Dtor();
                    operator delete(e);
                }
                it++;
            }
            while (it != elementsEnd);
        }
        elementsEnd = (El7 **)Erase7((int)this, (char *)elements, (char *)elementsEnd);
        El7 **g = (El7 **)DAT_00b4afcc;
        if (g != (El7 **)DAT_00b4afd0)
        {
            do
            {
                El7 *e = *g;
                if (e != 0)
                {
                    e->Dtor();
                    operator delete(e);
                }
                g++;
            }
            while (g != (El7 **)DAT_00b4afd0);
        }
        DAT_00b4afd0 = DAT_00b4afcc;
    }
    return 1;
}
#pragma code_seg()











