#include <string>
#include "cS3DVector2.h"
extern char PTR_FUN_00a80810_004859E0[];
struct Str_004859E0_004859E0 {
    void *vt;
    std::string s;
    int rc;
    Str_004859E0_004859E0() { vt = PTR_FUN_00a80810_004859E0; rc = 0; }
    ~Str_004859E0_004859E0() { vt = PTR_FUN_00a80810_004859E0; }
};
extern char DAT_00a8e224_004859E0[];
int __cdecl FUN_0090f574_004859E0(Str_004859E0_004859E0 *s, const char *fmt, ...);
struct L_004859E0_004859E0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void V4(Str_004859E0_004859E0 *); };
struct P_004859E0_004859E0 { char unknown_0x00[4]; float f4; char unknown_0x08[4]; float fc; char pad_0x10[0x24 - 0x10]; unsigned id; };
struct W_004859E0_004859E0 {
    char unknown_0x00[0x13c];
    L_004859E0_004859E0 *l;
    char pad_0x140[0x1ac - 0x140];
    float sc;
    P_004859E0_004859E0 *p;
    char unknown_0x1b4[4];
    char flag;
    char unknown_0x1b9[3];
    float o1bc, o1c0;
    bool GZAmCapturing_004859E0();
    void MoveObject_004859E0(P_004859E0_004859E0 *, float, float);
    bool DoEditMouseMove(int a, int b, int c);
};
#pragma code_seg(".text$004859E0")
bool W_004859E0_004859E0::DoEditMouseMove(int a, int b, int c)
{
    if (flag && GZAmCapturing_004859E0())
    {
        cS3DVector2 pt_004859E0((float)a * sc, (float)b * sc);
        pt_004859E0.x -= p->f4;
        pt_004859E0.y -= p->fc;
        pt_004859E0.x -= o1bc;
        pt_004859E0.y -= o1c0;
        MoveObject_004859E0(p, pt_004859E0.x + p->f4, pt_004859E0.y + p->fc);
    }
    Str_004859E0_004859E0 s;
    FUN_0090f574_004859E0(&s, DAT_00a8e224_004859E0, p ? p->id : 0, a, b, (double)((float)a * sc), (double)((float)b * sc));
    l->V4(&s);
    return true;
}
#pragma code_seg()



