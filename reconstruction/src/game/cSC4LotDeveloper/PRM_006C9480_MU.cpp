//@@block 006C9480
#define D4_006C9480(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define D16(a) D4_006C9480(a##A) D4_006C9480(a##B) D4_006C9480(a##C) D4_006C9480(a##D)
#define D32_006C9480(a) D16(a##X) D16(a##Y)
struct Sa_006C9480 { virtual void s0_006C9480(); virtual void s1(); virtual void s2(); virtual void s3_006C9480(); virtual void s4_006C9480(); virtual int Create(unsigned clsid, unsigned iid, void *out); };
struct Sb_006C9480 { virtual void b0_006C9480(); virtual void b1_006C9480(); virtual void b2_006C9480(); virtual void *Alloc(int n); virtual void Free(void *p); };
struct Hold_006C9480 { Sb_006C9480 *p; void F00411870_006C9480(); };
Sa_006C9480 *__cdecl GetSrv_008793ec_006C9480();
extern Sb_006C9480 *DAT_00b207e4_006C9480;
struct Node_006C9480 { Node_006C9480 *next, *prev; void *val; };
struct LList_006C9480 { Node_006C9480 *h; void F00413e60(); };
#define GETALLOC if (!DAT_00b207e4_006C9480) { Hold_006C9480 hd; hd.p = 0; Sa_006C9480 *sv = GetSrv_008793ec_006C9480(); if (sv) sv->Create(0x3ae4bea3, 0x3ae4beab, &hd); DAT_00b207e4_006C9480 = hd.p; hd.F00411870_006C9480(); }
struct Ob13b_006C9480 { virtual void a0_006C9480(); virtual void a1_006C9480(); virtual void Release(); D4_006C9480(b) virtual void c4_006C9480(); virtual void c5_006C9480(); virtual unsigned V9(); };
struct Ob13_006C9480 { virtual bool QI(unsigned id, Ob13b_006C9480 **out); virtual void a1_006C9480(); virtual void Release(); };
struct K13_006C9480 { int a, b; K13_006C9480(int x, int y) : a(x), b(y) {} };
struct Qs13_006C9480 { D32_006C9480(q) D4_006C9480(r) D4_006C9480(s) virtual void t0_006C9480(); virtual bool V41(LList_006C9480 *l, K13_006C9480 *a, K13_006C9480 *b, unsigned key, int n); };
struct T13_006C9480 {
    char pad_0xad[0x28];
    Qs13_006C9480 *q;
    Ob13b_006C9480 *GetFoundationByStandardCityCell(unsigned a1_006C9480, int a2, int a3);
};
#pragma code_seg(".text$006C9480")
Ob13b_006C9480 *T13_006C9480::GetFoundationByStandardCityCell(unsigned a1_006C9480, int a2, int a3)
{
    Ob13b_006C9480 *res = 0;
    K13_006C9480 r2_006C9480(a2, a3);
    K13_006C9480 r1_006C9480(a2, a3);
    LList_006C9480 lst;
    lst.h = 0;
    GETALLOC
    Node_006C9480 *nh = (Node_006C9480 *)DAT_00b207e4_006C9480->Alloc(0xc);
    nh->next = nh;
    nh->prev = nh;
    lst.h = nh;
    LList_006C9480 * a_27 = &lst;
    if (q->V41(a_27, &r2_006C9480, &r1_006C9480, 0x68fd0c69, -1))
    {
        Node_006C9480 *h = lst.h;
        for (Node_006C9480 *n = h->next; n != h; n = n->next)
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
        Node_006C9480 *fh = lst.h;
        GETALLOC
    DAT_00b207e4_006C9480->Free(fh);
    }
    return res;
}
#pragma code_seg()
