#include <list>
//@@block 00525DC0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Q525_00525DC0 { V1 V1 virtual void Release(); };
struct Occ525_00525DC0 { virtual bool QI(unsigned iid, void** out); };
struct P525_00525DC0 { V16 V16 V16 V4 V1 virtual bool Match(Q525_00525DC0* q); };
struct W525_00525DC0 { P525_00525DC0* p; Q525_00525DC0* key; };
struct S525_00525DC0 {
    V16 V16 V4 virtual bool Init(P525_00525DC0* p, Q525_00525DC0* q, int f);
    char pad_0x4[0xa04 - 4];
    std::list<W525_00525DC0> lst;
    bool InitiateSituationForOccupant(Occ525_00525DC0* o, P525_00525DC0* p);
};
#pragma code_seg(".text$00525DC0")
bool S525_00525DC0::InitiateSituationForOccupant(Occ525_00525DC0* o, P525_00525DC0* p)
{
    bool r = false;
    Q525_00525DC0* q = 0;
    if (o)
    {
        if (o->QI(0xa9b40f05, (void**)&q))
        {
            if (!p)
            {
                std::list<W525_00525DC0>::reverse_iterator e = lst.rend();
                std::list<W525_00525DC0>::reverse_iterator it = lst.rbegin();
                if (it != e)
                {
                    do
                    {
                        W525_00525DC0& w = *it;
                        if (w.p && (w.key == q || w.p->Match(q)))
                        {
                            p = w.p;
                            break;
                        }
                        ++it;
                    }
                    while (it != e);
                }
            }
            if (p)
            {
                r = Init(p, q, 1);
            }
        }
        Q525_00525DC0* c_13 = q;
        if (c_13)
        {
            c_13->Release();
        }
    }
    return r;
}
#pragma code_seg()
