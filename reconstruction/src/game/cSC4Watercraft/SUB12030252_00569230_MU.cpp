// frm1 NM 00569230: frame before/after/orig 0xb0/0x48/0x48; diff 14 -> 22; rules junk_all+tail8_Xf833e+tail4_Xf833e
#include "cS3DVector3.h"

typedef unsigned int u32_00569230;
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Xf833e_00569230 {
    unsigned char b0, b1; float m[9]; cS3DVector3 t; float s;
    __forceinline Xf833e_00569230() { Identity_00569230(); }
    __forceinline void Identity_00569230() {
        m[0] = 1.0f; m[3] = 0.0f; m[6] = 0.0f;
        m[1] = 0.0f; m[4] = 1.0f; m[7] = 0.0f;
        m[2] = 0.0f; m[5] = 0.0f; m[8] = 1.0f;
        s = 1.0f;
        t.x = 0.0f; t.y = 0.0f; t.z = 0.0f;
        b1 = 0; b0 = 0;
    } };
struct IUnk833e_00569230 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); };
struct IInfo833e_00569230 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void GetXf(Xf833e_00569230 *x); };   // slot 15
struct IMsg833e_00569230 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual u32_00569230 GetType();                         // slot 4
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual IInfo833e_00569230 *GetInfo();  // slot 32
};
struct IProp833e_00569230 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual bool Has(u32_00569230 id); };   // slot 22
struct IAuto833e_00569230;
struct ARef833e_00569230 {
    IAuto833e_00569230 *p;
    ARef833e_00569230 &operator=(IAuto833e_00569230 *q);   // 0x005447B0
    __forceinline IAuto833e_00569230 *operator->() { return p; }
};
struct IAuto833e_00569230 {
    V4 V1 virtual IProp833e_00569230 *Props();                  // slot 5
    V16 V16 V4 V4 V4 V1 V1 virtual void SetState(int s, int a, float b, int c, int d, int e, int f);   // slot 52
    virtual void Reset();                              // slot 53
    V4 V1 virtual int GetState();                      // slot 59
    char unknown_0x04[0x280]; ARef833e_00569230 m284;
};
struct IWM833e_00569230 { IAuto833e_00569230 *Look(cS3DVector3 pos, IAuto833e_00569230 *excl); };   // 0x00568C10
struct IMgr833e_00569230 { V16 V16 V4 V4 V4 V1 V1 virtual IWM833e_00569230 *GetWM(); };   // slot 46
extern IMgr833e_00569230 *gMgr833e_00569230;   // 0x00B43CEC
struct Craft833e_00569230 { void LoadDriveParameters(); };   // 0x00567310
struct Auto833e_00569230 { bool DoMessage(IMsg833e_00569230 *m); };   // 0x00507CD0
struct Wc833e_00569230 {
    char unknown_0x00[0x248]; ARef833e_00569230 m248; IUnk833e_00569230 *m24c; char unknown_0x250[0x50]; char m2a0;
    int DoMessage(IMsg833e_00569230 *msg);
};
#pragma code_seg(".text$00569230")
int Wc833e_00569230::DoMessage(IMsg833e_00569230 *msg)
{
    bool handled = false;
    {
        u32_00569230 t = msg->GetType();
        if (t != 0x26d31ec1)
        {
            if (t == 0xac400a31 && m2a0)
            {
                m2a0 = 0;
                IInfo833e_00569230 *inf = msg->GetInfo();
                if (inf)
                {
                    Xf833e_00569230 x;
                    inf->GetXf(&x);
                    if (x.b1 & 1)
                    {
                        cS3DVector3 pos = x.t;
                        IWM833e_00569230 *wm = gMgr833e_00569230->GetWM();
                        if (wm)
                        {
                            IAuto833e_00569230 *self = (IAuto833e_00569230 *)((char *)this - 0x38);
                            {
                                IAuto833e_00569230 *b = wm->Look(pos, self);
                                if (b && b != (IAuto833e_00569230 *)((char *)this - 0x38) && b->Props()->Has(0x4417)
                        && b->GetState() != 0x46 && b->GetState() != 0x47
                        && b->GetState() != 0x49 && b->GetState() != 0x48)
                                {
                                    m248 = b;
                                    m248->m284 = self;
                                    if (m248->GetState() == 0x4a || m248->GetState() == 0x4b || 0x4c == m248->GetState())
                                    {
                                        m248->Reset();
                                    }
                                    m248->SetState(0x4d, 0, -1.0f, 0, 0, 0, 0);
                                    if (m24c)
                                    {
                                        IUnk833e_00569230 *q = m24c;
                                        m24c = 0;
                                        q->Release();
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        else
        {
            ((Craft833e_00569230 *)((char *)this - 0x38))->LoadDriveParameters();
            handled = true;
        }
    }
    if (((Auto833e_00569230 *)this)->DoMessage(msg) || handled)
    {
        return 1;
    }
    return 0;
}
#pragma code_seg()
