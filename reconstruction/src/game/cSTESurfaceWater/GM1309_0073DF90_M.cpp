typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
extern unsigned char PTR_FUN_00ab3ad8;
extern unsigned char PTR_FUN_00ab3ae8;
extern unsigned char PTR_FUN_00ab3b00;

/* mac: cSTEOverlayManager::UpdateDecal (mac 004d97a0, calls) */

void __cdecl Free_0073DF90(void *);
struct L5650a0_0073DF90 { ~L5650a0_0073DF90(); };
struct R_0073DF90 { virtual void v0(); virtual void v1(); virtual void Release(); };
struct RP_0073DF90 { R_0073DF90 *p; __forceinline ~RP_0073DF90() { if (p) p->Release(); } };
struct FP_0073DF90 { void *p; __forceinline ~FP_0073DF90() { if (p) Free_0073DF90(p); } };
struct C_0073DF90 {
    void *vp0, *vp4, *vp8;
    char pad_0xc[0x14 - 0xc];
    RP_0073DF90 r14;
    FP_0073DF90 p18;
    char pad_0x1c[0x24 - 0x1c];
    FP_0073DF90 p24;
    char pad_0x28[0x30 - 0x28];
    L5650a0_0073DF90 l30;
    char pad_0x31[0x40 - 0x31];
    FP_0073DF90 p40;
    ~C_0073DF90();
};
#pragma code_seg(".text$0073DF90")
C_0073DF90::~C_0073DF90()
{
    vp0 = &PTR_FUN_00ab3b00;
    vp4 = &PTR_FUN_00ab3ae8;
    vp8 = &PTR_FUN_00ab3ad8;
}
#pragma code_seg()




