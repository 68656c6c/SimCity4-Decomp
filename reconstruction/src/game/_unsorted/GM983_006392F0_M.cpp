struct Sa {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual int Create(unsigned clsid, unsigned iid, void *out); };
struct Sb { virtual void a0(); virtual void a1(); virtual void vfn_0x08(); virtual void *Alloc(int n); virtual void Free(void *p); };
struct Hold { Sb *p; void F00411870(); };
Sa *__cdecl GetSrv_8793EC();
extern Sb *g_B207E4;
#define GETALLOC() if (!g_B207E4) { Hold h; h.p = 0; Sa *s = GetSrv_8793EC(); if (s) s->Create(0x3ae4bea3, 0x3ae4beab, &h.p); g_B207E4 = h.p; h.F00411870(); }
struct Qi { virtual void a0(); virtual void a1(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c();
    virtual bool Test(unsigned f);
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual bool X17();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual bool Y22(int p); };
struct U { virtual bool QI(unsigned iid, void *out); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual unsigned Id(); };
struct Nd { Nd *next, *prev; U *val; };
struct Ls { Nd *h; void Dtor_00413e60(); };
struct V2 { int x, y; };
struct Q {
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
    virtual bool Find(Ls *l, V2 *a, V2 *b, unsigned id, int n); };
struct Th { int pad[18]; Q *q; bool F(int p1, int p2, int p3); };
#pragma code_seg(".text$006392F0")
bool Th::F(int p1, int p2, int p3)
{
    Ls l;
    V2 pr;
    l.h = 0;
    GETALLOC();
    Nd *t = (Nd *)g_B207E4->Alloc(0xc);
    (t->next) = t;
    t->prev = t;
    pr.x = p1;
    pr.y = p2;
    l.h = t;
    bool r = false;
    q->Find(&l, &pr, &pr, 0, -1);
    Nd *hd = l.h;
    Nd *n = hd->next;
    if (n != hd)
    {
        do
        {
            U *u = n->val;
            p2 = (int)(u->Id());
            if (p2 != 0x278128a0)
            {
                if (p2 == 0x6a11bd2b)
                {
                    r = true;
                }
                else
                {
                    if (0xc772bf98 == p2)
                    {
                        Qi *qq = 0;
                        if (u->QI(0xa821ef94, &qq))
                        {
                            if (qq->X17())
                            {
                                if (!qq->Test(0x200000) || !qq->Y22(p3))
                                {
                                    r = true;
                                }
                            }
                        }
                        if (qq)
                        {
                            qq->Release();
                        }
                    }
                }
            }
            u->Release();
            n = n->next;
        }
        while (n != hd);
    }
    l.Dtor_00413e60();
    Nd *h2 = l.h;
    GETALLOC();
    g_B207E4->Free(h2);
    return r;
}
#pragma code_seg()






