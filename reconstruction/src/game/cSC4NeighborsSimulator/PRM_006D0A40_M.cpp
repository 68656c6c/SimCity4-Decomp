struct Sa {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual int Create(unsigned clsid, unsigned iid, void *out); };
struct Sb { virtual void a0(); virtual void a1(); virtual void vfn_0x08(); virtual void *Alloc(int n); virtual void Free(void *p); };
struct Hold { Sb *p; void F00411870(); };
Sa *__cdecl GetSrv_8793EC();
extern Sb *g_B207E0;
#define GETALLOC() if (!g_B207E0) { Hold h; h.p = 0; Sa *s = GetSrv_8793EC(); if (s) s->Create(0x3ae4bea3, 0x3ae4beab, &h.p); g_B207E0 = h.p; h.F00411870(); }
struct Sv { virtual void a0(); virtual void a1(); virtual void Release();
    virtual void bA0(); virtual void bA1(); virtual void bA2(); virtual void bA3();
    virtual void bB0(); virtual void bB1(); virtual void bB2(); virtual void bB3();
    virtual void bC0(); virtual void bC1(); virtual void bC2(); virtual void bC3();
    virtual void bD0(); virtual void bD1(); virtual void bD2(); virtual void bD3();
    virtual void cA0(); virtual void cA1(); virtual void cA2(); virtual void cA3();
    virtual void cB0(); virtual void cB1(); virtual void cB2(); virtual void cB3();
    virtual void cC0(); virtual void cC1(); virtual void cC2(); virtual void cC3();
    virtual void cD0(); virtual void cD1(); virtual void cD2(); virtual void cD3();
    virtual void dA0(); virtual void dA1(); virtual void dA2(); virtual void dA3();
    virtual void dB0(); virtual void dB1(); virtual void dB2(); virtual void dB3();
    virtual void dC0(); virtual void dC1(); virtual void dC2(); virtual void dC3();
    virtual void dD0(); virtual void dD1(); virtual void dD2(); virtual void dD3();
    virtual void eA0(); virtual void eA1(); virtual void eA2(); virtual void eA3();
    virtual void eB0(); virtual void eB1(); virtual void eB2(); virtual void eB3();
    virtual void eC0(); virtual void eC1(); virtual void eC2(); virtual void eC3();
    virtual void eD0(); virtual void eD1(); virtual void eD2(); virtual void eD3();
    virtual void vfn_0x10c(); virtual void vfn_0x110();
    virtual void Set(int *p); virtual void vfn_0x118(); virtual void Rm(); };
struct Nd { Nd *next, *prev; Sv *val; };
struct Ls { Nd *h; void Dtor_00411fe0(); };
struct O1 {
    virtual void oaA0(); virtual void oaA1(); virtual void oaA2(); virtual void oaA3();
    virtual void oaB0(); virtual void oaB1(); virtual void oaB2(); virtual void oaB3();
    virtual void oaC0(); virtual void oaC1(); virtual void oaC2(); virtual void oaC3();
    virtual void oaD0(); virtual void oaD1(); virtual void oaD2(); virtual void oaD3();
    virtual void obA0(); virtual void obA1(); virtual void obA2(); virtual void obA3();
    virtual void obB0(); virtual void obB1(); virtual void obB2(); virtual void obB3();
    virtual void obC0(); virtual void obC1(); virtual void obC2(); virtual void obC3();
    virtual void obD0(); virtual void obD1(); virtual void obD2(); virtual void obD3();
    virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
    virtual Sv *Get(); };
extern O1 *g_B43C94;
struct Th {
    virtual void taA0(); virtual void taA1(); virtual void taA2(); virtual void taA3();
    virtual void taB0(); virtual void taB1(); virtual void taB2(); virtual void taB3();
    virtual void taC0(); virtual void taC1(); virtual void taC2(); virtual void taC3();
    virtual void taD0(); virtual void taD1(); virtual void taD2(); virtual void taD3();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void Fill(Ls *l, int z);
    int pad0[7]; int f20; int pad1[6]; char f3c, f3d;
    void F(bool a, bool b);
};
#pragma code_seg(".text$006D0A40")
void Th::F(bool a, bool b)
{
    if (a || b)
    {
        Ls l;
        l.h = 0;
        GETALLOC();
        Nd *t = (Nd *)g_B207E0->Alloc(0xc);
        t->next = t;
        t->prev = t;
        l.h = t;
        Fill(&l, 0);
        Sv *sv = g_B43C94->Get();
        if (l.h->next != l.h)
        {
            do
            {
                Sv *u = l.h->prev->val;
                if (u)
                {
                    if (a)
                    {
                        u->Set(&f20);
                    }
                    if (b)
                    {
                        u->Rm();
                    }
                }
                Nd *e = l.h->prev;
                Nd *nx = e->next;
                Nd *pv = e->prev;
                pv->next = nx;
                nx->prev = pv;
                if (e->val)
                {
                    Sv * c_201 = e->val;
                    c_201->Release();
                }
                GETALLOC();
                g_B207E0->Free(e);
            }
            while (l.h->next != l.h);
        }
        if (a)
        {
            sv->Set(&f20);
        }
        if (b)
        {
            sv->Rm();
        }
        if (a)
        {
            f3c = 0;
        }
        if (b)
        {
            f3d = 0;
        }
        l.Dtor_00411fe0();
    }
}
#pragma code_seg()
