#include "cS3DVector3.h"
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
struct G4e_LP_00509290;
struct G4e_Model_00509290 { int p; void Light(G4e_LP_00509290*, int); };
struct G4e_Cam_00509290 { int f0, f4, f8, lvl; };
extern G4e_LP_00509290* g4e_lp_00509290;
extern G4e_Cam_00509290* g4e_cam_00509290;
extern cS3DVector3 g4e_th_00509290[];
extern float g4e_d2_00509290[];
struct G4e_Auto_00509290 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual bool HasFlag_00509290(int);
    char pad_0x4[0x40 - 4]; cS3DVector3 pos; char pad_0x4c[0x58 - 0x4c]; cS3DVector3 dir; cS3DVector3 lpos; cS3DVector3 ldir; char pad_0x7c[0x12c - 0x7c]; G4e_Model_00509290 model;
    void UpdateLighting();
};
#pragma code_seg(".text$00509290")
void G4e_Auto_00509290::UpdateLighting()
{
    G4e_LP_00509290* lp = g4e_lp_00509290;
    if (!HasFlag_00509290(0x100000) && lp && model.p) {
        int lvl = 0;
        if (g4e_cam_00509290) lvl = g4e_cam_00509290->lvl;
        cS3DVector3 dd;
        dd.x = dir.x - ldir.x;
        dd.y = dir.y - ldir.y;
        dd.z = dir.z - ldir.z;
        if ((float)fabs(dd.x) > g4e_th_00509290[lvl].x || (float)fabs(dd.y) > g4e_th_00509290[lvl].y || (float)fabs(dd.z) > g4e_th_00509290[lvl].z) goto doit;
        {
            float px = pos.x - lpos.x, py = pos.y - lpos.y, pz = pos.z - lpos.z;
            if (pz * pz + py * py + px * px > g4e_d2_00509290[lvl]) goto doit;
        }
        return;
doit:
        model.Light(lp, 0);
        lpos = pos;
        ldir = dir;
    }
}
#pragma code_seg()



