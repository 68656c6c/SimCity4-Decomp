#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#include <string.h>
#pragma intrinsic(strlen)
typedef unsigned int uint;
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
extern "C" int FUN_009ef059(void (*)());
extern "C" void FUN_00a7b3e0();
extern "C" void* PTR_FUN_00a80810[];
struct SS {
    char* b; char* e; char* c;
    void FUN_00407fa0(const char*, const char*, char*);
    void FUN_00408a70(const char*, const char*, char*);
    void FUN_0040ebc0(const char*, const char*, char*);
    void FUN_00410f00(const char*);
    __forceinline void appendLit(const char* s, char* al) { FUN_0040ebc0(s, s + strlen(s), al); }
};
struct RZStr { void** vt; SS s; char* rc; };
extern "C" RZStr DAT_00b22760;
extern "C" uint DAT_00b22774;
struct LotMgr {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual int v6(int, int, int); };
struct City { V16 V16 V16 V16 V16 V4 V4 V4 V1 virtual int w(); virtual int h(); };
extern "C" LotMgr* DAT_00b43d08;
extern "C" City* DAT_00b43cec;
__forceinline int FastFloor(float x) {
    float t = (x - 0.5f) + 12582912.0f;
    int i = *(int*)&t - 0x4B400000;
    int j = i + 1;
    if (x == (float)j) i = j;
    return i;
}
struct Aut {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual char Flag(uint);
    char unknown_0x04[0x3c];
    float x; float y; float z;
    RZStr* GetDebugFlagsText();
};
#pragma code_seg(".text$00511A90")
RZStr* Aut::GetDebugFlagsText() {
    char al;
    if (!(*(char*)&DAT_00b22774 & 1)) {
        uint g = DAT_00b22774 | 1;
        DAT_00b22774 = g;
        DAT_00b22760.s.b = 0;
        DAT_00b22760.s.e = 0;
        DAT_00b22760.s.c = 0;
        char* p = (char*)RZSTLAlloc(8);
        DAT_00b22760.s.b = p;
        DAT_00b22760.s.e = p;
        DAT_00b22760.s.c = p + 8;
        *p = 0;
        DAT_00b22760.vt = PTR_FUN_00a80810;
        DAT_00b22760.rc = 0;
        FUN_009ef059(FUN_00a7b3e0);
    }
    {
        RZStr t;
        t.s.b = 0; t.s.e = 0; t.s.c = 0;
        t.s.FUN_00407fa0("", "", &al);
        char* b = t.s.b;
        DAT_00b22760.s.FUN_00408a70(b, t.s.e, &al);
        if (b) RZSTLFree(b);
    }
    if (Flag(1)) DAT_00b22760.s.appendLit(" (remove)", &al);
    if (Flag(2)) DAT_00b22760.s.appendLit(" (self control)", &al);
    if (Flag(4)) DAT_00b22760.s.appendLit(" (reached dest)", &al);
    if (Flag(8)) DAT_00b22760.s.appendLit(" (collide)", &al);
    if (Flag(0x10)) DAT_00b22760.s.appendLit(" (stop light)", &al);
    if (Flag(0x20)) DAT_00b22760.s.appendLit(" (stopped)", &al);
    if (Flag(0x40)) DAT_00b22760.s.appendLit(" (special route)", &al);
    if (Flag(0x80)) DAT_00b22760.s.appendLit(" (Emergency!)", &al);
    if (Flag(0x100)) DAT_00b22760.s.appendLit(" (idle)", &al);
    if (Flag(0x200)) DAT_00b22760.s.appendLit(" (repathing)", &al);
    if (Flag(0x400)) DAT_00b22760.s.appendLit(" (teleporting)", &al);
    if (Flag(0x800)) DAT_00b22760.s.appendLit(" (ignore lights)", &al);
    if (Flag(0x1000)) DAT_00b22760.s.appendLit(" (ignore speed limit)", &al);
    if (Flag(0x2000)) DAT_00b22760.s.appendLit(" (ignore paths)", &al);
    if (Flag(0x4000)) DAT_00b22760.s.appendLit(" (ignore attractors)", &al);
    if (Flag(0x20000)) DAT_00b22760.s.appendLit(" (ignore roads)", &al);
    if (Flag(0x400000)) DAT_00b22760.s.appendLit(" (avoid lots)", &al);
    if (Flag(0x800000)) DAT_00b22760.s.appendLit(" (avoid roads)", &al);
    LotMgr* m = DAT_00b43d08;
    if (m) {
        int ix = FastFloor(x * 0.0625f);
        int iz = FastFloor(z * 0.0625f);
        if (ix >= 0 && iz >= 0 && ix < DAT_00b43cec->w() && iz < DAT_00b43cec->h()
            && m->v6(ix, iz, 0)) {
            DAT_00b22760.s.FUN_00410f00(" [ON LOT]");
        }
    }
    return &DAT_00b22760;
}
#pragma code_seg()








