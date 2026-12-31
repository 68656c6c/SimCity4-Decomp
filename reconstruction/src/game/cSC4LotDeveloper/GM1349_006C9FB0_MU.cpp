struct Sa_006C9FB0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual int Create(unsigned clsid, unsigned iid, void *out); };
struct Sb_006C9FB0 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void *Alloc(int n); virtual void Free(void *p); };
struct Hold_006C9FB0 { Sb_006C9FB0 *p; void F00411870_006C9FB0(); };
Sa_006C9FB0 *__cdecl GetSrv_8793EC_006C9FB0();
extern Sb_006C9FB0 *g_B207E4_006C9FB0;
#define GETALLOC_006C9FB0() if (!g_B207E4_006C9FB0) { Hold_006C9FB0 h; h.p = 0; Sa_006C9FB0 *s = GetSrv_8793EC_006C9FB0(); if (s) s->Create(0x3ae4bea3, 0x3ae4beab, &h.p); g_B207E4_006C9FB0 = h.p; h.F00411870_006C9FB0(); }
struct V3_006C9FB0 { int a, b, c, d; };
struct Qi_006C9FB0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void t();
    virtual bool Test(unsigned f); };
struct U { virtual bool QI(unsigned iid, void *out); virtual void vfn_0x04(); virtual void Release(); };
struct Nd_006C9FB0 { Nd_006C9FB0 *next, *prev; U *val; };
struct Ls_006C9FB0 { Nd_006C9FB0 *h; void Dtor_00413fe0(); };
struct Q_006C9FB0 {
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
    virtual bool Find(Ls_006C9FB0 *l, int *a, int *b, unsigned id, int n);
    virtual void vfn_0xa8(); virtual void vfn_0xac(); virtual void vfn_0xb0(); virtual void vfn_0xb4();
    virtual void vfn_0xb8(); virtual void vfn_0xbc();
    virtual void Notify(Ls_006C9FB0 *l); };
struct A {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void Get(V3_006C9FB0 *o); };
struct G6_006C9FB0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void Do(Ls_006C9FB0 *l); };
G6_006C9FB0 *__cdecl FUN_00602680_006C9FB0();
struct Fl_6C9FB0_006C9FB0 { int pad[10]; Q_006C9FB0 *q; void F(A *a); };
#pragma code_seg(".text$006C9FB0")
void Fl_6C9FB0_006C9FB0::F(A *a)
{
    V3_006C9FB0 buf;
    a->Get(&buf);
    Ls_006C9FB0 l;
    l.h = 0;
    GETALLOC_006C9FB0();
    Nd_006C9FB0 *t = (Nd_006C9FB0 *)g_B207E4_006C9FB0->Alloc(0xc);
    t->next = t; t->prev = t;
    l.h = t;
    int p1[2], p2[2];
    p2[0] = buf.a; p2[1] = buf.b; p1[0] = buf.c; p1[1] = buf.d;
    if (q->Find(&l, p2, p1, 0xc772bf98, -1)) {
        Nd_006C9FB0 *end = l.h;
        Nd_006C9FB0 *n = end->next;
        while (n != end) {
            U *u = n->val;
            Qi_006C9FB0 *qq = 0;
            u->QI(0xa821ef94, &qq);
            if (!qq->Test(0x200000)) {
                u->Release();
                Nd_006C9FB0 *nx = n->next;
                Nd_006C9FB0 *pv = n->prev;
                pv->next = nx;
                nx->prev = pv;
                GETALLOC_006C9FB0();
                g_B207E4_006C9FB0->Free(n);
                n = nx;
            } else {
                n = n->next;
            }
            if (qq) qq->Release();
        }
        FUN_00602680_006C9FB0()->Do(&l);
        q->Notify(&l);
    }
    l.Dtor_00413fe0();
}
#pragma code_seg()












