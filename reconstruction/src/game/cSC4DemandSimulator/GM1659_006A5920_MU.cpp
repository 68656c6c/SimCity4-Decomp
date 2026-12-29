//@@block 006A5920
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
template <class T> struct W_prmw_006A5920 { T v; W_prmw_006A5920() {} W_prmw_006A5920(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_006A5920 &operator=(T x) { v = x; return *this; } };
struct Dem11_006A5920 { V16 virtual void A(float); virtual void B(float); };
struct Eff11_006A5920 { W_prmw_006A5920<unsigned> id; float a; float b; };
struct EN11_006A5920 { EN11_006A5920* next; EN11_006A5920* prev; Eff11_006A5920 e; };
struct MN11_006A5920 { int c, pa, l, r, key; EN11_006A5920* list; };
struct MIt11_006A5920 { MN11_006A5920* n; MIt11_006A5920() {} MIt11_006A5920(const MIt11_006A5920& o) : n(o.n) {} };
struct Map11_006A5920 { MN11_006A5920* hdr; void find(MIt11_006A5920*, const unsigned*); };
extern Map11_006A5920 g_map11_006A5920;
struct DMap11_006A5920 { Dem11_006A5920*& operator[](const unsigned&); };
struct Sim11_006A5920 { char pad_0xad[0x50]; DMap11_006A5920 dm; void AddAgentEffect(unsigned id, bool add, float s); };
#pragma code_seg(".text$006A5920")
void Sim11_006A5920::AddAgentEffect(unsigned id, bool add, float s)
{
    Dem11_006A5920 *d;
    {
        Eff11_006A5920 *e;
        EN11_006A5920 *n;
        MIt11_006A5920 it;
        g_map11_006A5920.find(&it, &id);
        MN11_006A5920* c_117 = it.n;
        if (c_117 != g_map11_006A5920.hdr)
        {
            EN11_006A5920* h0 = c_117->list;
            EN11_006A5920*& h = *(EN11_006A5920**)&id;
            {
                {
                    n = h0->next;
                    h = h0;
                    if (n != h0)
                    {
                        do
                        {
                            e = &n->e;
                            d = dm[e->id];
                            if (e->a != 0.0f)
                            {
                                if (add)
                                {
                                    d->A(s * e->a);
                                }
                                else
                                {
                                    d->A(-(s * e->a));
                                }
                            }
                            if (e->b != 0.0f)
                            {
                                if (add)
                                {
                                    d->B(s * e->b);
                                }
                                else
                                {
                                    d->B(-(s * e->b));
                                }
                            }
                            n = n->next;
                        }
                        while (n != h);
                    }
                }
            }
        }
    }
}
#pragma code_seg()


