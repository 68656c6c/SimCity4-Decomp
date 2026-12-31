#include "cS3DVector3.h"
struct PSV2 { float x, z; };
struct PSStation {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void GetPos(cS3DVector3* out); };
struct PSX {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual bool Ok(); };
struct PSMgr {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual PSX* Find(PSStation* s); };
extern PSMgr* DAT_00b43d08;
float __cdecl LengthOfLine2D(const PSV2* a, const PSV2* b);
struct PSNode { PSNode* next; PSNode* prev; PSStation* s; };
struct cSC4ProtectionSimulator {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void Check(PSStation* s, int* flag, int a, int b);
    virtual void vfn_0x20();
    virtual void Dispatch(PSStation* s, int* out);
    char pad_0x4[0x7c - 4];
    PSNode* list;
    PSStation* DispatchFromNearestStation(float x, float z, int* out);
};
#pragma code_seg(".text$006F5B40")
PSStation* cSC4ProtectionSimulator::DispatchFromNearestStation(float x, float z, int* out)
{
    PSV2 pos;
    pos.x = x;
    pos.z = z;
    float best = 3.4028235e+38f;
    PSStation* bestS = 0;
    for (PSNode* n = list->next; n != list; n = n->next) {
        PSStation* s = n->s;
        int flag = 0;
        Check(s, &flag, 0, 0);
        if (flag) {
            PSX* px = DAT_00b43d08->Find(s);
            if (px == 0 || px->Ok()) {
                cS3DVector3 p3;
                s->GetPos(&p3);
                PSV2 p2;
                p2.x = p3.x;
                p2.z = p3.z;
                float d = LengthOfLine2D(&p2, &pos);
                if (d < best) {
                    best = d;
                    bestS = s;
                }
            }
        }
    }
    *out = 0;
    if (bestS) Dispatch(bestS, out);
    return bestS;
}
#pragma code_seg()


