struct N;
struct Ob_00655520 { void Fn_008090e0_00655520(); };
struct N { N *next; unsigned key; Ob_00655520 *val; };
#define ADV(n, key) { N *nx = (n)->next; if (nx) (n) = nx; else { unsigned i = (key) % (unsigned)(t->e - t->b); unsigned cnt = t->e - t->b; (n) = 0; do { i++; if (i >= cnt) break; (n) = t->b[i]; } while (!(n)); } }
struct Tex7_00655520 { void Release(); };
struct HN7_00655520 { HN7_00655520* next; unsigned key; Tex7_00655520* val; };
struct HT7_00655520;
struct It7_00655520 { HN7_00655520* cur; HT7_00655520* ht; };
struct BV7_00655520 { HN7_00655520** b; HN7_00655520** e; unsigned size() const { return e - b; } HN7_00655520* operator[](unsigned i) const { return b[i]; } };
struct HT7_00655520 { int h; BV7_00655520 v; void begin(It7_00655520* out); };
struct K7_00655520 { unsigned a, b, c; };
struct DB7_00655520 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void s6(K7_00655520*, Tex7_00655520**); };
extern unsigned g7_b46834_00655520;
extern HT7_00655520 g7_b46840_00655520;
extern DB7_00655520* g7_b4682c_00655520;
struct A7_00655520 { char p[0x14]; unsigned off; };
__forceinline HN7_00655520* next7_00655520(HN7_00655520* n, HT7_00655520* h)
{
    HN7_00655520* nx = n->next;
    if (nx) return nx;
    unsigned bk = n->key % h->v.size();
    unsigned sz = h->v.size();
    HN7_00655520* r = 0;
    while (!r && ++bk < sz) r = h->v[bk];
    return r;
}
#pragma code_seg(".text$00655520")
void __stdcall ChangeZoomLevel(A7_00655520* a)
{
    unsigned aoff = a->off;
    K7_00655520 k;
    k.c = 0;
    k.a = 0x7ab50e44;
    k.b = 0x1abe787d;
    {
        unsigned off = g7_b46834_00655520 = aoff;
        It7_00655520 it;
        g7_b46840_00655520.begin(&it);
        {
            HN7_00655520* n = it.cur;
            if (n)
            {
                HT7_00655520* ht = it.ht;
                Tex7_00655520** pv;
                do
                {
                    pv = &n->val;
                    if (*pv)
                    {
                        (*pv)->Release();
                        *pv = 0;
                    }
                    k.c = n->key + off;
                    g7_b4682c_00655520->s6(&k, pv);
                    n = next7_00655520(n, ht);
                }
                while (n);
            }
        }
    }
}
#pragma code_seg()




