#include <vector>
typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
#define out(x,y) do{}while(0)


struct PtA { virtual void s0(); virtual void AddRef(); };
struct GA { virtual void s0(); virtual void Lock(); virtual void Unlock(); virtual void s3(); virtual void s4(); virtual void s5(); virtual PtA *s6(int, int, int); };
extern GA *gA_b43d08;
struct ItemA { char pad_u1[0xc]; bool dirty; char p1; short x; short z; char pad_0x12[0x20 - 0x12]; PtA *obj; };
struct LNA { LNA *next; LNA *prev; ItemA *val; };
typedef std::vector<PtA *> VecA;
struct CA { char pad_u2[0x44]; LNA *hdr; void GetAllPortLots(VecA *out); };
#pragma code_seg(".text$006EA2F0")
void CA::GetAllPortLots(VecA *out)
{
    GA *g;
    LNA *h = hdr;
    for (LNA *n = h->next; n != h; n = n->next)
    {
        ItemA *it = n->val;
        if (it->dirty)
        {
            g = gA_b43d08;
            g->Lock();
            PtA *o = g->s6(it->x, it->z, 1);
            it->obj = o;
            if (o)
            {
                o->AddRef();
            }
            g->Unlock();
            it->dirty = 0;
        }
        PtA *o = it->obj;
        o->AddRef();
        out->push_back(o);
    }
}
#pragma code_seg()


