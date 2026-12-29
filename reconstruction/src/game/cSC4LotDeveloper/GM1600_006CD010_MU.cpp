//@@block 006CD010
typedef unsigned int u32_006CD010;
void __cdecl FUN_0090cf63_006CD010(void *);
template <class T> struct W_prmw_006CD010 { T v; W_prmw_006CD010() {} W_prmw_006CD010(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_006CD010 &operator=(T x) { v = x; return *this; } };
struct G207Rnd_006CD010 { u32_006CD010 R009136b1(u32_006CD010 n); };
extern G207Rnd_006CD010 DAT_00b49af0_006CD010;
struct G207Vec_006CD010 { u32_006CD010 *b, *e; };
struct G207Nd_006CD010 { G207Nd_006CD010 *next; u32_006CD010 val; };
struct G207It_006CD010 { G207Nd_006CD010 *cur; int pad; G207Nd_006CD010 *Adv0053dcf0(); };
struct G207H_006CD010 {
    W_prmw_006CD010<int> f0; u32_006CD010 *buck; int f8, fc, size;
    void Init00829bc0_006CD010(unsigned n); void Clr008eba60_006CD010(); G207Nd_006CD010 *Begin004b0390(G207It_006CD010 *o);
    G207H_006CD010() { buck = 0; f8 = 0; fc = 0; size = 0; Init00829bc0_006CD010(100); }
    ~G207H_006CD010() { Clr008eba60_006CD010(); if (buck) FUN_0090cf63_006CD010(buck); }
};
struct G207S_006CD010 { virtual void d0_006CD010(); virtual void d1_006CD010(); virtual void d2_006CD010(); virtual void d3_006CD010(); virtual void d4_006CD010(); virtual void d5_006CD010();
    virtual void d6_006CD010(); virtual void d7_006CD010(); virtual void d8_006CD010(); virtual void d9_006CD010(); virtual void d10_006CD010();
    virtual bool Has(u32_006CD010 id); virtual void d12_006CD010(); virtual void d13_006CD010();
    virtual int Fill(G207H_006CD010 *h, u32_006CD010 id); };
struct G207L_006CD010 { char pad[0x38]; G207S_006CD010 *s; u32_006CD010 Pick006CD010(G207Vec_006CD010 *v, float *unused); };
#pragma code_seg(".text$006CD010")
u32_006CD010 G207L_006CD010::Pick006CD010(G207Vec_006CD010 *v, float *unused)
{


    u32_006CD010 * c_946 = v->b;
    if (c_946 != v->e)
    {
        u32_006CD010 id = v->b[DAT_00b49af0_006CD010.R009136b1(v->e - v->b)];
        if (s->Has(id))
        {
            return id;
        }
        G207H_006CD010 h; G207It_006CD010 it;
        if (s->Fill(&h, id) && h.size != 0)
        {
            u32_006CD010 n = DAT_00b49af0_006CD010.R009136b1(h.size);
            h.Begin004b0390(&it);
            for (u32_006CD010 i = n; i != 0; i--)
            {
                G207Nd_006CD010 *x = it.cur->next;
                if (x == 0)
                {
                    x = it.Adv0053dcf0();
                }
                it.cur = x;
            }
            return it.cur->val;
        }
    }
    return 0;
}
#pragma code_seg()


