struct Sa_006DCDA0 { virtual void s0_006DCDA0(); virtual void s1(); virtual void s2(); virtual void s3_006DCDA0(); virtual void s4_006DCDA0(); virtual int Create(unsigned clsid, unsigned iid, void *out); };
struct Sb_006DCDA0 { virtual void b0_006DCDA0(); virtual void b1_006DCDA0(); virtual void b2_006DCDA0(); virtual void *Alloc(int n); virtual void Free(void *p); };
struct Hold_006DCDA0 { Sb_006DCDA0 *p; void F00411870_006DCDA0(); };
Sa_006DCDA0 *__cdecl GetSrv_008793ec_006DCDA0();
extern Sb_006DCDA0 *DAT_00b207e4_006DCDA0;
#include "LList.h"

#define GETALLOC if (!DAT_00b207e4_006DCDA0) { Hold_006DCDA0 hd; hd.p = 0; Sa_006DCDA0 *sv = GetSrv_008793ec_006DCDA0(); if (sv) sv->Create(0x3ae4bea3, 0x3ae4beab, &hd); DAT_00b207e4_006DCDA0 = hd.p; hd.F00411870_006DCDA0(); }
struct Ob12_006DCDA0 { virtual void a0_006DCDA0(); virtual void a1_006DCDA0(); virtual void Release(); virtual void a3_006DCDA0(); virtual void a4_006DCDA0(); virtual void a5_006DCDA0(); virtual unsigned V6(); };
struct K12_006DCDA0 { int a, b; };
struct Qs12_006DCDA0 {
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
    virtual void t0_006DCDA0(); virtual bool V41(LList *l, K12_006DCDA0 *a, K12_006DCDA0 *b, unsigned key, int n); };
bool __cdecl FUN_005fd480_006DCDA0(unsigned id, unsigned k, int *out);
struct T12_006DCDA0 {
    char unknown_0x00[0x20];
    Qs12_006DCDA0 *q;
    int F(int a1_006DCDA0, int a2);
};
#pragma code_seg(".text$006DCDA0")
int T12_006DCDA0::F(int a1_006DCDA0, int a2)
{
    K12_006DCDA0 k;
    k.a = a1_006DCDA0;
    k.b = a2;
    int total = 0;
    LList lst;
    lst.h = 0;
    GETALLOC
    Node *h0 = (Node *)DAT_00b207e4_006DCDA0->Alloc(0xc);
    h0->next = h0;
    h0->prev = h0;
    lst.h = h0;
    q->V41(&lst, &k, &k, 0x278128a0, -1);
    Ob12_006DCDA0 *o;
    Node *n = lst.h->next;
    if (n != lst.h)
    {
        do
        {
            o = (Ob12_006DCDA0 *)n->val;
            int tmp;
            unsigned a_3 = o->V6();
            if (FUN_005fd480_006DCDA0(a_3, 0xc8ed2d84, &tmp))
            {
                total += tmp;
            }
            o->Release();
            n = n->next;
        }
        while (n != lst.h);
    }
    lst.F00413e60();
    Node *hh = lst.h;
    GETALLOC
    DAT_00b207e4_006DCDA0->Free(hh);
    return total;
}
#pragma code_seg()
