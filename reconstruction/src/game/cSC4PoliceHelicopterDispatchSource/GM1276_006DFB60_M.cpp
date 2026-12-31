#include "cS3DVector3.h"

struct gm1276_V2_6DFB60 { float x, z; };
struct gm1276_St_6DFB60 {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void GetPos(cS3DVector3 *out);
};
float __cdecl gm1276_Len_6DFB60(const gm1276_V2_6DFB60 *a, const gm1276_V2_6DFB60 *b);
struct gm1276_N_6DFB60 { gm1276_N_6DFB60 *next; gm1276_N_6DFB60 *prev; gm1276_St_6DFB60 *s; };
struct gm1276_Sim_6DFB60 {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6();
    virtual void Check(gm1276_St_6DFB60 *s, int *flag, int a, int b);
    virtual void s8();
    virtual void Dispatch(gm1276_St_6DFB60 *s, int *out);
    char pad_0x4[0x1c - 4];
    gm1276_N_6DFB60 *list;
    gm1276_St_6DFB60 *DispatchFromNearestStation(float x, float z, int *out);
};
#pragma code_seg(".text$006DFB60")
gm1276_St_6DFB60 *gm1276_Sim_6DFB60::DispatchFromNearestStation(float x, float z, int *out)
{
    gm1276_V2_6DFB60 pos;
    pos.x = x;
    pos.z = z;
    float best = 3.4028235e+38f;
    gm1276_St_6DFB60 *bestS = 0;
    for (gm1276_N_6DFB60 *n = list->next; n != list; n = n->next) {
        gm1276_St_6DFB60 *s = n->s;
        int flag = 0;
        Check(s, &flag, 0, 0);
        if (flag) {
            cS3DVector3 p3;
            s->GetPos(&p3);
            gm1276_V2_6DFB60 p2;
            p2.x = p3.x;
            p2.z = p3.z;
            float d = gm1276_Len_6DFB60(&p2, &pos);
            if (d < best) {
                best = d;
                bestS = s;
            }
        }
    }
    *out = 0;
    if (bestS) Dispatch(bestS, out);
    return bestS;
}
#pragma code_seg()






