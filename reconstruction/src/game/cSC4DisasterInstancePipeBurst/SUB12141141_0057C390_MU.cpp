#include "cS3DVector3.h"
struct PS57_0057C390 { unsigned char a, b; short pad; float m[9]; cS3DVector3 pos; float s;
    __forceinline PS57_0057C390() { a = 0; b = 0; m[0] = 1.0f; m[3] = 0.0f; m[6] = 0.0f; m[1] = 0.0f; m[4] = 1.0f; m[7] = 0.0f; m[2] = 0.0f; m[5] = 0.0f; m[8] = 1.0f; s = 1.0f; } };
struct FX57_0057C390 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void Start(int x);
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void Set(PS57_0057C390* p); };
struct Mgr57_0057C390 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual bool Create(int id, FX57_0057C390** out); };
struct D57_0057C390 { char p[0x1c]; Mgr57_0057C390* mgr; void CreateParticleEffect(int id, cS3DVector3* pos, bool keep, FX57_0057C390** out); };
#pragma code_seg(".text$0057C390")
void D57_0057C390::CreateParticleEffect(int id, cS3DVector3* pos, bool keep, FX57_0057C390** out)
{
    *out = 0;
    if (mgr->Create(id, out))
    {
        PS57_0057C390 s;
        s.pos = *pos;
        s.b = 1;
        s.a = 1;
        (*out)->Set(&s);
        (*out)->Start(0);
        if (!keep)
        {
            (*out)->Release();
            *out = 0;
        }
    }
}
#pragma code_seg()
