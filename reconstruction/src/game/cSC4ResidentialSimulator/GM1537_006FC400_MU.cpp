#include <vector>
#include "SC4Point.h"
typedef unsigned int uint;
typedef std::vector<SC4Point<float> > PV_006FC400;
struct Curve_006FC400 { char FUN_005f4620(void *); void FUN_005f4480(PV_006FC400 *); };
struct IRes_006FC400 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void *s9(uint); };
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
    v.push_back(SC4Point<float>(0.0f, 100.0f));
    v.push_back(SC4Point<float>(100.0f, 100.0f));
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








