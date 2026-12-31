#include "cS3DVector3.h"
#define F_0055DD50(T,o) (*(T*)((char*)this+(o)))
struct M3D_0055DD50 { cS3DVector3 r0_0055DD50, r1_0055DD50, r2_0055DD50; M3D_0055DD50(float g) : r0_0055DD50(g, g, g), r1_0055DD50(g, g, g), r2_0055DD50(g, g, g) {} };
struct Prm_0055DD50 { char a; char b; char unknown_0x02[2]; M3D_0055DD50 m; cS3DVector3 pos; float w; Prm_0055DD50() : m(0), pos(0, 0, 0) {} };
struct VB_0055DD50 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void s10(Prm_0055DD50*); };
struct Model_0055DD50 { virtual int s0();
    virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44();
    virtual void s18(int, float); };
struct Gl_0055DD50 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void s28(int); virtual void vfn_0x74(); virtual void s30(int); };
extern Gl_0055DD50* DAT_00b43dd0_0055DD50;
extern float DAT_00b22978_0055DD50;
char FUN_007fede0_0055DD50(void*, Model_0055DD50**);
void FUN_0080b830_0055DD50(void*, M3D_0055DD50*);
struct Tween_0055DD50 { float FUN_004fa960(); };
struct Veh_0055DD50 { void UpdateMotionBlur(int); };
template <class T> inline T *W_addr_0055DD50(T &r) { return &r; }
#pragma code_seg(".text$0055DD50")
void Veh_0055DD50::UpdateMotionBlur(int)
{
    float t;
    unsigned char idx = F_0055DD50(unsigned char,0x2b4);
    Model_0055DD50** slot = (Model_0055DD50**)((char*)this + idx * 4 + 0x2a4);
    char created = 0;
    Model_0055DD50* model = *slot;
    float cur;
    if (0 == model)
    {
        if (FUN_007fede0_0055DD50((char*)this + 0x11c, &model))
        {
            *slot = model;
            created = 1;
        }
        if (!model)
        {
            goto skip;
        }
    }
    {
        M3D_0055DD50 m(DAT_00b22978_0055DD50);
        FUN_0080b830_0055DD50((char*)this + 0x58, &m);
        {
            Prm_0055DD50 p;
            p.m = m;
            p.pos = F_0055DD50(cS3DVector3,0x40);
            p.w = 1.0f;
            p.b = 5;
            p.a = 2;
            ((VB_0055DD50*)((((char*)model + 4)) + *(int*)(*(int*)(((char*)model + 4)) + 4)))->s10((&p));
        }
        {
            Gl_0055DD50* g = DAT_00b43dd0_0055DD50;
            if (created)
            {
                g->s28(model->s0());
            }
            else
            {
                g->s30(model->s0());
            }
        }
    }
    skip:
    {
        cur = ((Tween_0055DD50*)((char*)this + 0x1b0))->FUN_004fa960();
        float alpha = 1.0f < cur ? 1.0f : cur;
        int n;
        n = 4;
        do
        {
            model = ((Model_0055DD50**)((char*)this + 0x2a4))[idx];
            if (model)
            {
                model->s18(1, alpha);
            }
            t = alpha - 0.33333334f;
            alpha = t > 0.0f ? t : 0.0f;
            if (0 < idx)
            {
                --idx;
            }
            else
            {
                idx = 3;
            }
        }
        while (!(!--n));
        F_0055DD50(unsigned char,0x2b4) = (unsigned char)(((int)F_0055DD50(unsigned char,0x2b4) + 1) % 4);
    }
}
#pragma code_seg()
