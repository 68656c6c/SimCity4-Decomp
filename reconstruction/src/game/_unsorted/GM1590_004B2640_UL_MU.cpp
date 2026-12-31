#include <vector>
template class std::vector<unsigned long>;
struct Sa_004B2640 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual int Create(unsigned clsid, unsigned iid, void *out); };
struct Sb_004B2640 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void *Alloc(int n); virtual void Free(void *p); };
struct Hold_004B2640 { Sb_004B2640 *p; void F00411870_004B2640(); };
Sa_004B2640 *__fastcall GetSrv_8793EC_004B2640();
extern Sb_004B2640 *g_B207E4_004B2640;
#define GETALLOC_004B2640() if (!g_B207E4_004B2640) { Hold_004B2640 h; h.p = 0; Sa_004B2640 *s = GetSrv_8793EC_004B2640(); if (s) s->Create(0x3ae4bea3, 0x3ae4beab, &h.p); g_B207E4_004B2640 = h.p; h.F00411870_004B2640(); }
struct V2_004B2640 { int x, y; };
struct U { virtual bool QI(unsigned iid, void *out); virtual void vfn_0x04(); virtual void Release(); };
struct Nd_004B2640 { Nd_004B2640 *next, *prev; U *val; };
struct Ls_004B2640 { Nd_004B2640 *h; void Dtor_00413e60(); };
typedef std::vector<unsigned long> Vec_004B2640;
struct P2_004B2640 { char unknown_0x00[0x54]; Vec_004B2640 v; };
struct A {
    virtual void aaA0(); virtual void aaA1(); virtual void aaA2(); virtual void aaA3();
    virtual void aaB0(); virtual void aaB1(); virtual void aaB2(); virtual void aaB3();
    virtual void aaC0(); virtual void aaC1(); virtual void aaC2(); virtual void aaC3();
    virtual void aaD0(); virtual void aaD1(); virtual void aaD2(); virtual void aaD3();
    virtual void abA0(); virtual void abA1(); virtual void abA2(); virtual void abA3();
    virtual void abB0(); virtual void abB1(); virtual void abB2(); virtual void abB3();
    virtual void abC0(); virtual void abC1(); virtual void abC2(); virtual void abC3();
    virtual void abD0(); virtual void abD1(); virtual void abD2(); virtual void abD3();
    virtual void acA0(); virtual void acA1(); virtual void acA2(); virtual void acA3();
    virtual void acB0(); virtual void acB1(); virtual void acB2(); virtual void acB3();
    virtual void acC0(); virtual void acC1(); virtual void acC2(); virtual void acC3();
    virtual void acD0(); virtual void acD1(); virtual void acD2(); virtual void acD3();
    virtual void vfn_0xc0(); virtual void vfn_0xc4(); virtual void vfn_0xc8(); virtual void vfn_0xcc();
    virtual void vfn_0xd0(); virtual void vfn_0xd4(); virtual void vfn_0xd8(); virtual void vfn_0xdc();
    virtual void vfn_0xe0(); virtual void vfn_0xe4(); virtual void vfn_0xe8();
    virtual void Get(int *x, int *y); };
struct Q_004B2640 {
    virtual void qaA0(); virtual void qaA1(); virtual void qaA2(); virtual void qaA3();
    virtual void qaB0(); virtual void qaB1(); virtual void qaB2(); virtual void qaB3();
    virtual void qaC0(); virtual void qaC1(); virtual void qaC2(); virtual void qaC3();
    virtual void qaD0(); virtual void qaD1(); virtual void qaD2(); virtual void qaD3();
    virtual void qbA0(); virtual void qbA1(); virtual void qbA2(); virtual void qbA3();
    virtual void qbB0(); virtual void qbB1(); virtual void qbB2(); virtual void qbB3();
    virtual void qbC0(); virtual void qbC1(); virtual void qbC2(); virtual void qbC3();
    virtual void qbD0(); virtual void qbD1(); virtual void qbD2(); virtual void qbD3();
    virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
    virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9c();
    virtual bool Find(Ls_004B2640 *l, V2_004B2640 *a, V2_004B2640 *b, unsigned id, int n);
    virtual void vfn_0xa4(); virtual void vfn_0xa8(); virtual void vfn_0xac(); virtual void vfn_0xb0();
    virtual void vfn_0xb4(); virtual void vfn_0xb8(); virtual void vfn_0xbc();
    virtual void Notify(Ls_004B2640 *l); };
struct O2 {
    virtual void oaA0(); virtual void oaA1(); virtual void oaA2(); virtual void oaA3();
    virtual void oaB0(); virtual void oaB1(); virtual void oaB2(); virtual void oaB3();
    virtual void oaC0(); virtual void oaC1(); virtual void oaC2(); virtual void oaC3();
    virtual void oaD0(); virtual void oaD1(); virtual void oaD2(); virtual void oaD3();
    virtual void obA0(); virtual void obA1(); virtual void obA2(); virtual void obA3();
    virtual void obB0(); virtual void obB1(); virtual void obB2(); virtual void obB3();
    virtual void obC0(); virtual void obC1(); virtual void obC2(); virtual void obC3();
    virtual void obD0(); virtual void obD1(); virtual void obD2(); virtual void obD3();
    virtual void vfn_0x80(); virtual void vfn_0x84();
    virtual Q_004B2640 *Get(); };
extern O2 *g_B43CEC_004B2640;
struct Th_004B2640 { char unknown_0x00[0xa50]; unsigned id; void FUN_004b19a0_004B2640(Vec_004B2640 *v); void F(A *a, P2_004B2640 *p); };
#pragma code_seg(".text$004B2640")
void Th_004B2640::F(A *a, P2_004B2640 *p)
{
    Ls_004B2640 l;
    V2_004B2640 pr;
    int o1, o2;
    l.h = 0;
    GETALLOC_004B2640();
    Nd_004B2640 *t = (Nd_004B2640 *)g_B207E4_004B2640->Alloc(0xc);
    t->next = t;
    t->prev = t;
    l.h = t;
    a->Get(&o1, &o2);
    Q_004B2640 *q = g_B43CEC_004B2640->Get();
    Vec_004B2640 *v = &p->v;
    FUN_004b19a0_004B2640(v);
    pr.x = o1;
    pr.y = o2;
    q->Find(&l, &pr, &pr, id, -1);
    Nd_004B2640 *hd = l.h;
    Nd_004B2640 *n = hd->next;
    if (n != hd)
    {
        do
        {
            U * c_51 = n->val;
            unsigned long x = 0;
            if (c_51->QI(0xe9793a65, &x))
            {
                v->push_back(x);
            }
            n = n->next;
        }
        while (n != l.h);
    }
    q->Notify(&l);
    l.Dtor_00413e60();
    Nd_004B2640 *h2 = l.h;
    GETALLOC_004B2640();
    g_B207E4_004B2640->Free(h2);
}
#pragma code_seg()






