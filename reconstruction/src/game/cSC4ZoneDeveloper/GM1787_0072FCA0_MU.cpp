struct Sa_0072FCA0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual int Create(unsigned clsid, unsigned iid, void *out); };
struct Sb_0072FCA0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void *Alloc(int n); virtual void Free(void *p); };
struct Hold_0072FCA0 { Sb_0072FCA0 *p; void F00411870_0072FCA0(); };
Sa_0072FCA0 *__cdecl GetSrv_8793EC_0072FCA0();
extern Sb_0072FCA0 *g_B207E4_0072FCA0;
#define GETALLOC_0072FCA0() if (!g_B207E4_0072FCA0) { Hold_0072FCA0 h; h.p = 0; Sa_0072FCA0 *s = GetSrv_8793EC_0072FCA0(); if (s) s->Create(0x3ae4bea3, 0x3ae4beab, &h.p); g_B207E4_0072FCA0 = h.p; h.F00411870_0072FCA0(); }
struct Qi_0072FCA0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual bool Chk(unsigned f); };
struct U { virtual bool QI(unsigned iid, void *out); virtual void vfn_0x04(); virtual void Release(); };
struct Nd_0072FCA0 { Nd_0072FCA0 *next, *prev; U *val; };
struct Ls_0072FCA0 { Nd_0072FCA0 *h; void Dtor_00413e60_0072FCA0();
    __forceinline Ls_0072FCA0() : h(0) { GETALLOC_0072FCA0(); Nd_0072FCA0 *t = (Nd_0072FCA0 *)g_B207E4_0072FCA0->Alloc(0xc); t->next = t; t->prev = t; h = t; }
    __forceinline ~Ls_0072FCA0() { Dtor_00413e60_0072FCA0(); Nd_0072FCA0 *p = h; GETALLOC_0072FCA0(); g_B207E4_0072FCA0->Free(p); } };
struct V2_0072FCA0 { int x, y; };
struct Q_0072FCA0 {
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
    virtual void vfn_0xa0();
    virtual bool Find(Ls_0072FCA0 *l, V2_0072FCA0 *a, V2_0072FCA0 *b, unsigned id, int n);
    virtual void vfn_0xa8(); virtual void vfn_0xac(); virtual void vfn_0xb0(); virtual void vfn_0xb4();
    virtual void vfn_0xb8(); virtual void vfn_0xbc();
    virtual void Notify(Ls_0072FCA0 *l); };
struct Th_0072FCA0 { int pad[12]; Q_0072FCA0 *q; Qi_0072FCA0 *F(int p1, int p2, unsigned p3); };
#pragma code_seg(".text$0072FCA0")
Qi_0072FCA0 *Th_0072FCA0::F(int p1, int p2, unsigned p3)
{
    Qi_0072FCA0 *res = 0;
    Ls_0072FCA0 l;
    V2_0072FCA0 pr;
    pr.x = p1;
    pr.y = p2;
    q->Find(&l, &pr, &pr, 0xc772bf98, -1);
    for (Nd_0072FCA0 *n = l.h->next; n != l.h; n = n->next)
    {
        Qi_0072FCA0 *qq = 0;
        if (n->val->QI(0xa821ef94, &qq) && qq->Chk(p3))
        {
            res = qq;
            if (qq)
                qq->Release();
            break;
        }
        if (qq)
            qq->Release();
    }
    q->Notify(&l);
    return res;
}
#pragma code_seg()
