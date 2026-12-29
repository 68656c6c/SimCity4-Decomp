//@@block 006FC400
#include <vector>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
typedef unsigned int uint;
struct Pt_006FC400 { float x, y; Pt_006FC400(float a, float b) : x(a), y(b) {} Pt_006FC400(const Pt_006FC400 &o) : x(o.x), y(o.y) {} };
typedef std::vector<Pt_006FC400> PV_006FC400;
struct Curve_006FC400 { char FUN_005f4620(void *); void FUN_005f4480(PV_006FC400 *); };
struct IRes_006FC400 { V4 V4 V1 virtual void *s9(uint); };
struct ResSim_006FC400 { void Get(IRes_006FC400 *r, Curve_006FC400 *c1, Curve_006FC400 *c2, Curve_006FC400 *c3, bool flag); };
#pragma code_seg(".text$006FC400")
void ResSim_006FC400::Get(IRes_006FC400 *r, Curve_006FC400 *c1, Curve_006FC400 *c2, Curve_006FC400 *c3, bool flag)
{
    uint ids[6];
    ids[0] = 0xc9299662;
    ids[1] = 0xc92d7ec0;
    ids[2] = 0xe921a936;
    ids[3] = 0xa92ae3bd;
    ids[4] = 0xa92d9fcd;
    ids[5] = 0x2921a9cc;
    PV_006FC400 v;
    v.push_back(Pt_006FC400(0.0f, 100.0f));
    v.push_back(Pt_006FC400(100.0f, 100.0f));
    uint *k = flag ? &ids[0] : &ids[3];
    void *o = r->s9(k[0]);
    if (o)
        c1->FUN_005f4620(o);
    else
        c1->FUN_005f4480(&v);
    o = r->s9(k[1]);
    if (o)
        c2->FUN_005f4620(o);
    else
        c2->FUN_005f4480(&v);
    o = r->s9(k[2]);
    if (o)
        c3->FUN_005f4620(o);
    else
        c3->FUN_005f4480(&v);
}
#pragma code_seg()








