#include <list>
#include <new>
#include <stddef.h>
#include "cS3DVector3.h"
#include "cGZAllocatorServiceSTLAllocator.h"

class cISC4Occupant;
typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccupantList_004FC440;
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
__forceinline OccupantList_004FC440::iterator FindOccupant_004FC440(OccupantList_004FC440::iterator f, OccupantList_004FC440::iterator l, cISC4Occupant *occupant)
{
    for (; f != l; ++f)
        if (*f == occupant)
            break;
    return f;
}
struct OccupantKey_004FC440 { int a; int id; };
struct R830_004FC440 { int v; R830_004FC440(); R830_004FC440(const R830_004FC440 &); };
struct D98_830_004FC440 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual bool s22(int); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual R830_004FC440 s25(int); };
struct D78_830_004FC440 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual bool s7(int); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual R830_004FC440 s10(int); };
struct cSC4Aircraft_004FC440 {
    V4 V4 V1 V1 virtual void s10(cS3DVector3 *);
    V16 V16 V4 V4 V1 virtual void s52(int, int, float, int, int, int, int);
    char pad[0x1e0];
    int f1e4;
};
struct Obj830_004FC440 { V16 V16 V16 V1 virtual void s49(OccupantList_004FC440 *); };
struct D08_830_004FC440 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual Obj830_004FC440 *s14(int); };
struct LS830_004FC440 { V16 V16 V16 virtual void s48(OccupantList_004FC440 *); };
struct CF4_830_004FC440 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual bool s11(float, float); virtual void vfn_0x30(); virtual float s13(float, float);
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual float s29(); };
extern D98_830_004FC440 *DAT_00b43d98_004FC440;
extern D78_830_004FC440 *DAT_00b43d78_004FC440;
extern D08_830_004FC440 *DAT_00b43d08_004FC440;
extern LS830_004FC440 *DAT_00b43d0c_004FC440;
extern CF4_830_004FC440 *DAT_00b43cf4_004FC440;
extern float DAT_00b21af8_004FC440;
extern int DAT_00b098dc_004FC440;
struct TN2_830_004FC440 { int c; TN2_830_004FC440 *p, *l, *r; cISC4Occupant *key; cSC4Aircraft_004FC440 *val; };
struct MapIt830_004FC440 { TN2_830_004FC440 *n; int FUN_005d17c0(); };
struct cSC4AircraftManager_004FC440 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual bool s19_004FC440(int, cS3DVector3 *);
    char pad[0xa88 - 4];
    TN2_830_004FC440 *fa88;
    cSC4Aircraft_004FC440 *CreateAircraft(int, OccupantKey_004FC440 *k, int a3, int, int, int, int);
};
#pragma code_seg(".text$004FC440")
cSC4Aircraft_004FC440 *cSC4AircraftManager_004FC440::CreateAircraft(int, OccupantKey_004FC440 *k, int a3, int, int, int, int)
{
    long val = DAT_00b098dc_004FC440;
    cSC4Aircraft_004FC440 *found = 0;
    bool isX = false;
    if (k->a == 0)
    {
        unsigned id = k->id;
        if (id != 0)
        {
            D98_830_004FC440 *d98 = DAT_00b43d98_004FC440;
            if (d98->s22(id))
            {
                isX = true;
                val = d98->s25(id).v;
            }
            else
            {
                D78_830_004FC440 *d78 = DAT_00b43d78_004FC440;
                if (d78->s7(id))
                    val = d78->s10(id).v;
            }
            Obj830_004FC440 *o = DAT_00b43d08_004FC440->s14(id);
            if (o != 0)
            {
                {
                    OccupantList_004FC440 l;
                    o->s49(&l);
                    TN2_830_004FC440 *hdr = fa88;
                    {
                    MapIt830_004FC440 it;
                    it.n = hdr->l;
                    if (it.n != hdr)
                    {
                        OccupantList_004FC440::iterator le = l.end();
                        OccupantList_004FC440::iterator lb = l.begin();
                        do
                        {
                            cISC4Occupant *key = it.n->key;
                            cSC4Aircraft_004FC440 *v = it.n->val;
                            if (FindOccupant_004FC440(lb, le, key) != le)
                            {
                                found = v;
                                break;
                            }
                            it.FUN_005d17c0();
                        }
                        while (it.n != hdr);
                    }
                    }
                    DAT_00b43d0c_004FC440->s48(&l);
                }
                if (found != 0)
                {
                    {
                    cS3DVector3 p(DAT_00b21af8_004FC440, DAT_00b21af8_004FC440, DAT_00b21af8_004FC440);
                    if (!s19_004FC440(a3, &p))
                        return 0;
                    CF4_830_004FC440 *cf = DAT_00b43cf4_004FC440;
                    float ht;
                    if (cf->s11(p.x, p.z))
                        ht = cf->s13(p.x, p.z);
                    else
                        ht = cf->s29();
                    p.y = ht + 200.0f;
                    found->s10(&p);
                    }
                    found->f1e4 = val;
                    if (isX)
                    {
                        found->s52(0x35, 0, 10000.0f, 0, 0, 0, 0);
                        found->s52(0x33, 0, -1.0f, 0, 0, 0, 0);
                        return found;
                    }
                    found->s52(0x39, 0, -1.0f, 0, 0, 0, 0);
                }
            }
        }
    }
    return found;
}
#pragma code_seg()
