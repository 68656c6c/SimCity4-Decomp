// @place 0052BD30 ?Run@CsSituation_0052BD30@@QAEHM@Z
#include <hash_set>
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
extern float g_b227e0_0052BD30;
struct CsOwner_0052BD30 { char pad[0x28]; void *id; };
struct CsOcc_0052BD30 {
    V4 V1 V1 V1 virtual void GetPos(cS3DVector3 *);
    V16 V16 V16 virtual CsOwner_0052BD30 *GetOwner(); V1 V1 virtual int GetType();
};
struct CsPtrHash_0052BD30 { size_t operator()(CsOcc_0052BD30 *p) const { return (size_t)p; } };
typedef std::hash_set<CsOcc_0052BD30 *, CsPtrHash_0052BD30> CsSet_0052BD30;
struct CsAuto_0052BD30 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void GetPos(cS3DVector3 *);
};
struct CsSrc_0052BD30 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual int Kind(); virtual void vfn_0x4c(); virtual float Radius(); virtual float Limit();
};
struct CsMgr_0052BD30 { V16 V16 V1 virtual void Done(CsSet_0052BD30 *); };
extern CsMgr_0052BD30 *g_csMgr_0052BD30;
float CsDist2_0052BD30(cS3DVector3 *, cS3DVector3 *);
struct CsSituation_0052BD30 {
    char pad[0x9f4]; CsSrc_0052BD30 *src; char p2[0xa48 - 0x9f8]; int status; CsAuto_0052BD30 *automaton;
    char p3[0xa80 - 0xa50]; float timer;
    char Collect_0052BD30(int kind, CsSet_0052BD30 *s);
    void Finish(int status);
    int Run(float dt);
};

int CsSituation_0052BD30::Run(float dt)
{
    int st = status;
    if (src && automaton) {
        cS3DVector3 pos(g_b227e0_0052BD30);
        automaton->GetPos(&pos);
        CsSet_0052BD30 set(100);
        Collect_0052BD30(src->Kind(), &set);
        float r = src->Radius();
        float r2 = r * r;
        cS3DVector3 p(g_b227e0_0052BD30);
        CsSet_0052BD30::const_iterator it;
        for (it = set.begin(); it != set.end(); ++it) {
            CsOcc_0052BD30 *o = *it;
            if (o->GetType() == 0x34) {
              CsOwner_0052BD30 *ow = o->GetOwner();
              if (ow->id == automaton) {
                o->GetPos(&p);
                p.y = pos.y;
                if (CsDist2_0052BD30(&p, &pos) <= r2) {
                    timer += dt;
                    dt = timer * 0.001f;
                    if (src->Limit() <= dt)
                        st = 2;
                    goto done;
                }
              }
            }
        }
        timer = 0;
done:
        g_csMgr_0052BD30->Done(&set);
    }
    Finish(st);
    return st;
}
