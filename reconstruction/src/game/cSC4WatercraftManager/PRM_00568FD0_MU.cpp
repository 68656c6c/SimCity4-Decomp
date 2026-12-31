#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
#pragma intrinsic(sqrt)
struct Boat568_00568FD0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void GetPos(cS3DVector3* p);
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40();
    virtual float Rad(); };
struct LN568_00568FD0 { LN568_00568FD0* next; LN568_00568FD0* prev; Boat568_00568FD0* val; };
struct Cf0568_00568FD0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual bool Ok(int a, int b, int c, int d); };
struct Cf4568_00568FD0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70();
    virtual float Lvl(); };
struct Cec568_00568FD0 { V64 V16 V16 V1 virtual void C2W(int a, int b, float* x, float* z); };
extern Cf0568_00568FD0* g_b43cf0_00568FD0;
extern Cf4568_00568FD0* g_b43cf4_00568FD0;
extern Cec568_00568FD0* g_b43cec_00568FD0;
extern float g_b22a80_00568FD0;
struct WM568_00568FD0 { char unknown_0x00[0x44]; LN568_00568FD0* list; char ClearToLaunchBoat(int a1, int a2, int a3); };
#pragma code_seg(".text$00568FD0")
char WM568_00568FD0::ClearToLaunchBoat(int a1, int a2, int a3)
{
    if (g_b43cf0_00568FD0->Ok(a1, a2, a3, 0))
    {
        cS3DVector3 p;
        p.y = g_b43cf4_00568FD0->Lvl();
        p.x = 0;
        p.z = 0;
        g_b43cec_00568FD0->C2W(a1, a2, &p.x, &p.z);
        LN568_00568FD0* n = list->next;
        while (n != list)
        {
            cS3DVector3 v(g_b22a80_00568FD0, g_b22a80_00568FD0, g_b22a80_00568FD0);
            if (n->val)
            {
                Boat568_00568FD0* c_20 = n->val;
                c_20->GetPos(&v);
                float dx = v.x - p.x;
                float dy = v.y - p.y;
                float dz = v.z - p.z;
                float d = (float)sqrt(dz * dz + dy * dy + dx * dx);
                if (d < n->val->Rad())
                {
                    return 0;
                }
            }
            n = n->next;
        }
        return 1;
    }
    else
    {
        return 0;
    }
}
#pragma code_seg()
