void RZSTLFree(void *block);
extern void* const gm1330_vt_a80810_DFB_004DFB40[];
extern void* const gm1330_vt_a92ec0_DFB_004DFB40[];
extern void* const gm1330_vt_a92eb8_DFB_004DFB40[];
struct Str_DFB40_004DFB40 { void *p; ~Str_DFB40_004DFB40() { if (p) RZSTLFree(p); } };
struct Obj_DFB40_004DFB40 { const void *vt; Str_DFB40_004DFB40 s; ~Obj_DFB40_004DFB40() { vt = gm1330_vt_a80810_DFB_004DFB40; } };
struct M0c_DFB40_004DFB40 { ~M0c_DFB40_004DFB40(); char d[0x20]; };
struct M40_DFB40_004DFB40 { void *p; int x; void Destroy_4de9d0_004DFB40(); ~M40_DFB40_004DFB40() { Destroy_4de9d0_004DFB40(); if (p) RZSTLFree(p); } };
struct M74_DFB40_004DFB40 { ~M74_DFB40_004DFB40(); int a, b; };
struct M7c_DFB40_004DFB40 { ~M7c_DFB40_004DFB40(); int a; };
struct C_004DFB40_004DFB40 {
    const void *vt0;
    const void *vt4;
    int f8;
    M0c_DFB40_004DFB40 m0c;
    Obj_DFB40_004DFB40 m2c;
    char unknown_0x34[0xc];
    M40_DFB40_004DFB40 m40;
    Obj_DFB40_004DFB40 m48;
    char unknown_0x50[0xc];
    Obj_DFB40_004DFB40 m5c;
    char unknown_0x64[0xc];
    void *p70;
    M74_DFB40_004DFB40 m74;
    M7c_DFB40_004DFB40 m7c;
    ~C_004DFB40_004DFB40();
};
#pragma code_seg(".text$004DFB40")
C_004DFB40_004DFB40::~C_004DFB40_004DFB40()
{
    vt0 = gm1330_vt_a92ec0_DFB_004DFB40;
    vt4 = gm1330_vt_a92eb8_DFB_004DFB40;
    operator delete(p70);
}
#pragma code_seg()






