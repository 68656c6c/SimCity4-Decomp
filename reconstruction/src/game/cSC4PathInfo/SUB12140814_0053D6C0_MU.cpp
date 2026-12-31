#include "cS3DVector3.h"
#pragma intrinsic(sqrt)
extern const float DAT_00b09fe8_0053D6C0;
struct VecV3_N_0053D6C0 { cS3DVector3* b; cS3DVector3* e; unsigned size() const { return e - b; } cS3DVector3& front() { return *b; } cS3DVector3& back() { return e[-1]; } };
struct PI_N_0053D6C0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual char Is3D_0053D6C0(); char GetDestinationPoint(VecV3_N_0053D6C0* path, cS3DVector3* from, cS3DVector3* out, int* idx); };
#pragma code_seg(".text$0053D6C0")
char PI_N_0053D6C0::GetDestinationPoint(VecV3_N_0053D6C0* path, cS3DVector3* from, cS3DVector3* out, int* idx)
{
    bool found = false;
    float best = 3.4028235e38f;
    if (*idx < 0 || (unsigned)*idx >= path->size())
        *idx = 0;
    cS3DVector3 d = path->back() - path->front();
    double inv = DAT_00b09fe8_0053D6C0 / d.Length();
    cS3DVector3 n = d * inv;
    int i = 0;
    for (cS3DVector3* p = path->b; p != path->e; ++p, ++i)
    {
        if (i >= *idx)
        {
            cS3DVector3 v;
            v = *p - *from;
            if (!Is3D_0053D6C0())
                v.y = 0.0f;
            float len = v.Length();
            if (len > 0.0f)
            {
                double k = DAT_00b09fe8_0053D6C0 / v.Length();
                cS3DVector3 u = v; u.x *= k; u.y *= k; u.z *= k;
                if (n.Dot(u) > -0.2f)
                {
                    found = true;
                    if (len < best)
                    {
                        *out = *p;
                        best = len;
                        *idx = i;
                    }
                }
            }
        }
    }
    return found;
}
#pragma code_seg()
