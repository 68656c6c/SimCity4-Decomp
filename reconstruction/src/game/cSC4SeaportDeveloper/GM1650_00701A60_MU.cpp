struct Sa_00701A60 { virtual void s0_00701A60(); virtual void s1(); virtual void s2(); virtual void s3_00701A60(); virtual void s4_00701A60(); virtual int Create(unsigned clsid, unsigned iid, void *out); };
struct Sb_00701A60 { virtual void b0_00701A60(); virtual void b1_00701A60(); virtual void b2_00701A60(); virtual void *Alloc(int n); virtual void Free(void *p); };
struct Hold_00701A60 { Sb_00701A60 *p; void F00411870_00701A60(); };
Sa_00701A60 *__cdecl GetSrv_008793ec_00701A60();
extern Sb_00701A60 *DAT_00b207e4_00701A60;
#include "LList.h"

#define GETALLOC if (!DAT_00b207e4_00701A60) { Hold_00701A60 hd; hd.p = 0; Sa_00701A60 *sv = GetSrv_008793ec_00701A60(); if (sv) sv->Create(0x3ae4bea3, 0x3ae4beab, &hd); DAT_00b207e4_00701A60 = hd.p; hd.F00411870_00701A60(); }
struct Ob14b_00701A60 { virtual void a0_00701A60(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vkeepn0_4_0_00701A60();  virtual void c4_00701A60(); virtual void c5_00701A60(); virtual void c6_00701A60(); virtual void V11(int a); };
struct Ob14_00701A60 { virtual bool QI(unsigned id, Ob14b_00701A60 **out); };
struct Gs14_00701A60 {
    virtual void gXA0(); virtual void gXA1(); virtual void gXA2(); virtual void gXA3();
    virtual void gXB0(); virtual void gXB1(); virtual void gXB2(); virtual void gXB3();
    virtual void gXC0(); virtual void gXC1(); virtual void gXC2(); virtual void gXC3();
    virtual void gXD0(); virtual void gXD1(); virtual void gXD2(); virtual void gXD3();
    virtual void gYA0(); virtual void gYA1(); virtual void gYA2(); virtual void gYA3();
    virtual void gYB0(); virtual void gYB1(); virtual void gYB2(); virtual void gYB3();
    virtual void gYC0(); virtual void gYC1(); virtual void gYC2(); virtual void gYC3();
    virtual void gYD0(); virtual void gYD1(); virtual void gYD2(); virtual void gYD3();
    virtual void hA0(); virtual void hA1(); virtual void hA2(); virtual void hA3();
    virtual void hB0(); virtual void hB1(); virtual void hB2(); virtual void hB3();
    virtual void hC0(); virtual void hC1(); virtual void hC2(); virtual void hC3();
    virtual void hD0(); virtual void hD1(); virtual void hD2(); virtual void hD3();
    virtual void V48(LList *l); };
extern Gs14_00701A60 *DAT_00b43d0c_00701A60;
struct T14_00701A60 {
    void Fn_00701190_00701A60(unsigned a1, LList *l, int a2);
    void F(unsigned a1, int a2, int a3);
};
#pragma code_seg(".text$00701A60")
void T14_00701A60::F(unsigned a1, int a2, int a3)
{
    LList lst;
    lst.h = 0;
    GETALLOC
    Node *hn = (Node *)DAT_00b207e4_00701A60->Alloc(0xc);
    hn->next = hn;
    hn->prev = hn;
    lst.h = hn;
    Fn_00701190_00701A60(a1, &lst, a2);
    Node *n = lst.h->next;
    if (n != lst.h)
    {
        do
        {
            Ob14_00701A60 *o = (Ob14_00701A60 *)n->val;
            {
                Ob14b_00701A60 *t = 0;
                o->QI(0xe9793a65, &t);
                Ob14b_00701A60 *p = t;
                if (p)
                {
                    p->AddRef();
                    if (t)
                    {
                        t->Release();
                    }
                    p->V11(a3);
                    p->Release();
                }
            }
            n = n->next;
        }
        while (n != lst.h);
    }
    DAT_00b43d0c_00701A60->V48(&lst);
    lst.F00413e60();
    Node * c_127 = lst.h;
    GETALLOC
    DAT_00b207e4_00701A60->Free(c_127);
}
#pragma code_seg()


