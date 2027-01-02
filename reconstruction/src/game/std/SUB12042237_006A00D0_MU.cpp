#include <vector>
#include "cRZRandom.h"
typedef unsigned int uint;
struct Info { int p[6]; int m18; };
struct G1_006A00D0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual uint vf6(uint, uint, int); };
struct G2_006A00D0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual Info* vf13(uint); };
extern G1_006A00D0* DAT_00b43d08_006A00D0;
extern G2_006A00D0* DAT_00b43d10_006A00D0;
extern cRZRandomSuper DAT_00b48630_006A00D0;
struct Pair { uint a; int b; };
typedef std::vector<uint> UV_006A00D0;
typedef uint E;
#define ID(x) (x)
struct Cls_006A00D0 {
  char pad_u1[0x68];
  std::vector<Pair*> pairs;
  uint SelectProp(std::vector<uint>* list, uint a, uint b);
};
#pragma code_seg(".text$006A00D0")
uint Cls_006A00D0::SelectProp(std::vector<uint>* list, uint a, uint b)
{
    G2_006A00D0* g2 = DAT_00b43d10_006A00D0;
    uint k = DAT_00b43d08_006A00D0->vf6(a, b, 0);
    UV_006A00D0 v1;
    v1.reserve(list->size());
    UV_006A00D0 v2;
    v2.reserve(list->size());
    uint c1 = 0;
    uint c2 = 0;
    for (std::vector<uint>::iterator it = list->begin(); it != list->end(); ++it)
    {
        E id = ID(*it);
        int t = g2->vf13((uint)id)->m18;
        if (t == 0)
        {
            v1.push_back(id);
            c1++;
        }
        else
        {
            for (std::vector<Pair*>::iterator q = pairs.begin(); q != pairs.end(); ++q)
            {
                if ((*q)->b == t && (*q)->a == k)
                {
                    v2.push_back(id);
                    c2++;
                    break;
                }
            }
        }
    }
    if (c2)
        return (uint)v2[DAT_00b48630_006A00D0.RandomUint32Uniform(c2)];
    if (c1)
        return (uint)v1[DAT_00b48630_006A00D0.RandomUint32Uniform(c1)];
    return 0;
}
#pragma code_seg()
