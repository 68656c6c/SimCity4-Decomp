struct Sa_006C9480 { virtual void s0_006C9480(); virtual void s1(); virtual void s2(); virtual void s3_006C9480(); virtual void s4_006C9480(); virtual int Create(unsigned clsid, unsigned iid, void *out); };
struct Sb_006C9480 { virtual void b0_006C9480(); virtual void b1_006C9480(); virtual void b2_006C9480(); virtual void *Alloc(int n); virtual void Free(void *p); };
struct Hold_006C9480 { Sb_006C9480 *p; void F00411870_006C9480(); };
Sa_006C9480 *__cdecl GetSrv_008793ec_006C9480();
extern Sb_006C9480 *DAT_00b207e4_006C9480;
#include "LList.h"

#define GETALLOC if (!DAT_00b207e4_006C9480) { Hold_006C9480 hd; hd.p = 0; Sa_006C9480 *sv = GetSrv_008793ec_006C9480(); if (sv) sv->Create(0x3ae4bea3, 0x3ae4beab, &hd); DAT_00b207e4_006C9480 = hd.p; hd.F00411870_006C9480(); }
struct Ob13b_006C9480 { virtual void a0_006C9480(); virtual void a1_006C9480(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void c4_006C9480(); virtual void c5_006C9480(); virtual unsigned V9(); };
struct Ob13_006C9480 { virtual bool QI(unsigned id, Ob13b_006C9480 **out); virtual void a1_006C9480(); virtual void Release(); };
struct K13_006C9480 { int a, b; K13_006C9480(int x, int y) : a(x), b(y) {} };
struct Qs13_006C9480 {
    virtual void qXA0(); virtual void qXA1(); virtual void qXA2(); virtual void qXA3();
    virtual void qXB0(); virtual void qXB1(); virtual void qXB2(); virtual void qXB3();
    virtual void qXC0(); virtual void qXC1(); virtual void qXC2(); virtual void qXC3();
    virtual void qXD0(); virtual void qXD1(); virtual void qXD2(); virtual void qXD3();
    virtual void qYA0(); virtual void qYA1(); virtual void qYA2(); virtual void qYA3();
    virtual void qYB0(); virtual void qYB1(); virtual void qYB2(); virtual void qYB3();
    virtual void qYC0(); virtual void qYC1(); virtual void qYC2(); virtual void qYC3();
    virtual void qYD0(); virtual void qYD1(); virtual void qYD2(); virtual void qYD3();
    virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
    virtual void vfn_0x90(); virtual void s1(); virtual void s2(); virtual void vfn_0x9c();
    virtual void t0_006C9480(); virtual bool V41(LList *l, K13_006C9480 *a, K13_006C9480 *b, unsigned key, int n); };
struct T13_006C9480 {
    char unknown_0x00[0x28];
    Qs13_006C9480 *q;
    Ob13b_006C9480 *GetFoundationByStandardCityCell(unsigned a1_006C9480, int a2, int a3);
};
#pragma code_seg(".text$006C9480")
Ob13b_006C9480 *T13_006C9480::GetFoundationByStandardCityCell(unsigned a1_006C9480, int a2, int a3)
{
    Ob13b_006C9480 *res = 0;
    K13_006C9480 r2_006C9480(a2, a3);
    K13_006C9480 r1_006C9480(a2, a3);
    LList lst;
    lst.h = 0;
    GETALLOC
    Node *nh = (Node *)DAT_00b207e4_006C9480->Alloc(0xc);
    nh->next = nh;
    nh->prev = nh;
    lst.h = nh;
    if (q->V41(&lst, &r2_006C9480, &r1_006C9480, 0x68fd0c69, -1))
    {
        Node *h = lst.h;
        for (Node *n = h->next; n != h; n = n->next)
        {
            Ob13_006C9480 *o = (Ob13_006C9480 *)n->val;
            if (!res)
            {
                Ob13b_006C9480 *t;
                if (o->QI(0xc8fce101, &t))
                {
                    if (t->V9() == a1_006C9480)
                    {
                        res = t;
                    }
                    t->Release();
                }
            }
            o->Release();
        }
    }
    lst.F00413e60();
    {
        Node *fh = lst.h;
        GETALLOC
    DAT_00b207e4_006C9480->Free(fh);
    }
    return res;
}
#pragma code_seg()
