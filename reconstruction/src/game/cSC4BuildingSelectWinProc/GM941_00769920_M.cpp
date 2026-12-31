typedef unsigned int uint;
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Str { void* vt; char* b; char* e; char* c; int x; Str* FUN_00578390(); };
void RZSTLFree(void *block);
int FUN_0090f574(Str*, const char*, ...);
struct Msg { uint type; uint a; uint b; uint c; };
char FUN_0043f530(Msg*);
char FUN_009afe69(void*, uint, int);
char FUN_009afd9d(void*, uint, Str*);
struct D {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void s12(int); virtual int s13(); virtual void s14(uint); };
extern D* DAT_00b43d24;
struct W { V64 V4 V1 virtual void s69(); virtual void s70(); };
struct cSC4BuildingSelectWinProc_00769920 {
    int vt; int f4; int f8; void* fc; W* f10; W* f14; char f18;
    void FUN_007697f0(uint);
    void FUN_00769890(uint);
    void FUN_007696d0();
    void FUN_00769660(char);
    char DoWinProcMessage(void* a1, Msg* m);
};
#pragma code_seg(".text$00769920")
char cSC4BuildingSelectWinProc_00769920::DoWinProcMessage(void* a1, Msg* m)
{
    if (m->type == 3) {
        if (!FUN_0043f530(m)) return 1;
        if (m->a == 0x287259f6) {
            D* dd = DAT_00b43d24;
            uint v = m->b;
            switch (v) {
            case 0x2000:
            case 0x2001:
            case 0x2002:
            case 0x2003:
                if (m->c) {
                    FUN_007697f0(v);
                    FUN_007696d0();
                    return 0;
                }
                FUN_00769890(v);
                FUN_007696d0();
                return 0;
            case 0xbc61548:
            case 0x2bc619f3:
                FUN_00769660(f18 == 0);
                return 0;
            case 0xcbc61559:
                dd->s12(0);
                FUN_009afe69(fc, 0xcbc61559, 1);
                FUN_009afe69(fc, 0xebc61560, 0);
                return 0;
            case 0xebc619fd:
                f10->s70();
                f14->s69();
                f18 = 1;
                return 0;
            case 0xebc61560:
                dd->s12(1);
                FUN_009afe69(fc, 0xebc61560, 1);
                FUN_009afe69(fc, 0xcbc61559, 0);
                return 0;
            case 0xcbc61567:
                f14->s70();
                f10->s69();
                f18 = 0;
                return 0;
            }
        }
    } else if (m->type == 0x682876c9 && m->a == 0xabc61550) {
        D* d = DAT_00b43d24;
        Str s;
        d->s14(m->b);
        s.FUN_00578390();
        FUN_0090f574(&s, "%d", d->s13());
        FUN_009afd9d(fc, 0xabc61589, &s);
        s.vt = (void*)0xa80810;
        if (s.b) RZSTLFree(s.b);
    }
    return 0;
}
#pragma code_seg()






