#include "cS3DVector3.h"
struct O9050_004F9050 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void Set(int, long, int); virtual int Get(int); };
struct L9050_004F9050 { L9050_004F9050* next; };
struct C9050_004F9050 {
    char unknown_0x00[0x10]; O9050_004F9050* m10; char pad_0x14[0xc]; cS3DVector3 a; char pad_0x2c[0x20]; L9050_004F9050* m4c; char pad_0x50[4]; cS3DVector3 b;
    void UpdatePosition(); void Effects_004F9050(); void Pan3D_004F9050();
};
#pragma code_seg(".text$004F9050")
void C9050_004F9050::UpdatePosition()
{
    if (m4c->next != m4c)
    {
        switch (m10->Get(0x39))
        {
        case 0x0a63a543:
            Effects_004F9050();
            break;
        case 0x7dcded3d:
            Pan3D_004F9050();
            break;
        }
    }
    cS3DVector3 p;
    if (m4c->next == m4c)
        p = a;
    else
        p = b;
    m10->Set(0x20, (long)p.x, 1);
    m10->Set(0x21, (long)p.y, 1);
    m10->Set(0x22, (long)p.z, 0);
}
#pragma code_seg()
