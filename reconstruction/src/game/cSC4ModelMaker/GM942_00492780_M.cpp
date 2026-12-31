struct Sa { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual int Create(unsigned clsid, unsigned iid, void *out); };
struct Sb { virtual void b0(); virtual void b1(); virtual void b2(); virtual void *Alloc(int n); virtual void Free(void *p); };
struct Hold { Sb *p; void F00411870(); };
Sa *__cdecl GetSrv_008793ec();
extern Sb *DAT_00b207e4;
#include "LList.h"

#define GETALLOC if (!DAT_00b207e4) { Hold hd; hd.p = 0; Sa *sv = GetSrv_008793ec(); if (sv) sv->Create(0x3ae4bea3, 0x3ae4beab, &hd); DAT_00b207e4 = hd.p; hd.F00411870(); }
struct B15 { virtual void a0(); virtual void a1(); virtual void a2(); virtual int V3();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void vfn_0x1c();
    virtual void b4(); virtual void b5(); virtual void b6(); virtual void V11(); virtual void c12(); virtual void c13(); virtual unsigned V14(); };
struct Ob15 { virtual void a0(); virtual void a1(); virtual void Release();
    virtual void bA0(); virtual void bA1(); virtual void bA2(); virtual void bA3();
    virtual void bB0(); virtual void bB1(); virtual void bB2(); virtual void bB3();
    virtual void bC0(); virtual void bC1(); virtual void bC2(); virtual void bC3();
    virtual void bD0(); virtual void bD1(); virtual void bD2(); virtual void bD3();
    virtual B15 *V19(); };
struct Q15 {
    virtual void qXA0(); virtual void qXA1(); virtual void qXA2(); virtual void qXA3();
    virtual void qXB0(); virtual void qXB1(); virtual void qXB2(); virtual void qXB3();
    virtual void qXC0(); virtual void qXC1(); virtual void qXC2(); virtual void qXC3();
    virtual void qXD0(); virtual void qXD1(); virtual void qXD2(); virtual void qXD3();
    virtual void qYA0(); virtual void qYA1(); virtual void qYA2(); virtual void qYA3();
    virtual void qYB0(); virtual void qYB1(); virtual void qYB2(); virtual void qYB3();
    virtual void qYC0(); virtual void qYC1(); virtual void qYC2(); virtual void qYC3();
    virtual void qYD0(); virtual void qYD1(); virtual void qYD2(); virtual void qYD3();
    virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
    virtual void r4(); virtual void r5(); virtual void V38(LList *l, int a, int b, int c, int d); };
struct T15 {
    char unknown_0x00[0x54];
    Q15 *q;
    int pad2;
    int m5c;
    void F(unsigned sh);
};
#pragma code_seg(".text$00492780")
void T15::F(unsigned sh)
{
    LList lst;
    lst.h = 0;
    GETALLOC
    Node *h0 = (Node *)DAT_00b207e4->Alloc(0xc);
    h0->next = h0;
    h0->prev = h0;
    lst.h = h0;
    unsigned bit = 1 << sh;
    q->V38(&lst, 0, 0, m5c, -1);
    Node *h = lst.h;
    Node *n = h->next;
    if (n != h)
    {
        do
        {
            Ob15 *o = (Ob15 *)n->val;
            B15 *b = o->V19();
            if (b)
            {
                if (b->V3())
                {
                    if (!(bit & b->V14()))
                    {
                        b->V11();
                    }
                }
            }
            o->Release();
            n = n->next;
        }
        while (n != h);
    }
    lst.F00413e60();
    Node * c_53 = *(Node * *)&lst.h;
    GETALLOC
    DAT_00b207e4->Free(c_53);
}
#pragma code_seg()
