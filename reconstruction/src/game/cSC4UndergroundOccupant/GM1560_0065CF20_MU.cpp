//@@block 0065CF20
struct N_s0065CF20_0065CF20;
struct Ob_0065CF20_0065CF20 { void Fn_008090e0_0065CF20_0065CF20(); };
struct N_s0065CF20_0065CF20 { N_s0065CF20_0065CF20 *next; unsigned key; Ob_0065CF20_0065CF20 *val; };
#define ADV(n, key) { N_s0065CF20_0065CF20 *nx = (n)->next; if (nx) (n) = nx; else { unsigned i = (key) % (unsigned)(t->e - t->b); unsigned cnt = t->e - t->b; (n) = 0; do { i++; if (i >= cnt) break; (n) = t->b[i]; } while (!(n)); } }
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Tex7_0065CF20_0065CF20 { void Release(); };
struct HN7_0065CF20_0065CF20 { HN7_0065CF20_0065CF20* next; unsigned key; Tex7_0065CF20_0065CF20* val; };
struct HT7_0065CF20_0065CF20;
struct It7_0065CF20_0065CF20 { HN7_0065CF20_0065CF20* cur; HT7_0065CF20_0065CF20* ht; };
struct BV7_0065CF20_0065CF20 { HN7_0065CF20_0065CF20** b; HN7_0065CF20_0065CF20** e; unsigned size() const { return e - b; } HN7_0065CF20_0065CF20* operator[](unsigned i) const { return b[i]; } };
struct HT7_0065CF20_0065CF20 { int h; BV7_0065CF20_0065CF20 v; void begin(It7_0065CF20_0065CF20* out); };
struct K7_0065CF20_0065CF20 { unsigned a, b, c; };
struct DB7_0065CF20_0065CF20 { V4 V1 V1 virtual void s6(K7_0065CF20_0065CF20*, Tex7_0065CF20_0065CF20**); };
extern unsigned g7_b0b374_0065CF20_0065CF20;
extern HT7_0065CF20_0065CF20 g7_b45278_0065CF20_0065CF20;
extern DB7_0065CF20_0065CF20* g7_b45258_0065CF20_0065CF20;
struct A7_0065CF20_0065CF20 { char p[0x14]; unsigned off; };
__forceinline HN7_0065CF20_0065CF20* next7_0065CF20_0065CF20(HN7_0065CF20_0065CF20* n, HT7_0065CF20_0065CF20* h)
{
    HN7_0065CF20_0065CF20* nx = n->next;
    if (nx) return nx;
    unsigned bk = n->key % h->v.size();
    unsigned sz = h->v.size();
    HN7_0065CF20_0065CF20* r = 0;
    while (!r && ++bk < sz) r = h->v[bk];
    return r;
}
#pragma code_seg(".text$0065CF20")
void __stdcall F7_0065CF20_0065CF20(A7_0065CF20_0065CF20* a)
{
    unsigned aoff = a->off;
    K7_0065CF20_0065CF20 k;
    k.c = 0;
    k.a = 0x7ab50e44;
    k.b = 0x1abe787d;
    {
        unsigned off = g7_b0b374_0065CF20_0065CF20 = aoff;
        It7_0065CF20_0065CF20 it;
        g7_b45278_0065CF20_0065CF20.begin(&it);
        {
            HN7_0065CF20_0065CF20* n = it.cur;
            if (n)
            {
                HT7_0065CF20_0065CF20* ht = it.ht;
                Tex7_0065CF20_0065CF20** pv;
                do
                {
                    pv = &n->val;
                    if (*pv)
                    {
                        (*pv)->Release();
                        *pv = 0;
                    }
                    k.c = n->key + off;
                    g7_b45258_0065CF20_0065CF20->s6(&k, pv);
                    n = next7_0065CF20_0065CF20(n, ht);
                }
                while (n);
            }
        }
    }
}
#pragma code_seg()





