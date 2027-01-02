#include "cS3DVector3.h"
struct KLXf {
    unsigned char f0, f1; float m[9]; cS3DVector3 p; float s;
    KLXf() { f1 = 0; f0 = 0; m[0] = 1.0f; m[3] = 0; m[6] = 0; m[1] = 0; m[4] = 1.0f; m[7] = 0; m[2] = 0; m[5] = 0; m[8] = 1.0f; s = 1.0f; p.x = 0; p.y = 0; p.z = 0; }
};
struct KLEff {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void SetXf(KLXf *t); };
struct KLTorch { char unknown_0x00[0x30]; KLEff *eff; cS3DVector3 pos; void UpdateTorchEffect(); };
#pragma code_seg(".text$00580760")
void KLTorch::UpdateTorchEffect()
{
    if (eff) {
        KLXf t;
        t.p.x = pos.x;
        t.p.y = pos.y;
        t.p.z = pos.z;
        t.f1 = 1;
        t.f0 = 1;
        eff->SetXf(&t);
    }
}
#pragma code_seg()




