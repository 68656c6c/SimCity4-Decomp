#define V1_0064FD00(a) virtual void a();
#define V4_0064FD00(a) V1_0064FD00(a##0) V1_0064FD00(a##1) V1_0064FD00(a##2) V1_0064FD00(a##3)
#define V16_0064FD00(a) V4_0064FD00(a##0) V4_0064FD00(a##1) V4_0064FD00(a##2) V4_0064FD00(a##3)
struct Sa_0064FD00 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual int Create(unsigned c, unsigned i, void *out); };
struct Sb_0064FD00 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void *Alloc(int n); virtual void Free(void *p); };
struct Hold_0064FD00 { Sb_0064FD00 *p; void F_00411870_0064FD00(); };
Sa_0064FD00 *__cdecl GetSrv_8793EC_0064FD00();
extern Sb_0064FD00 *g_B207E4_0064FD00;
#define GETA_0064FD00(G) if (!G) { Hold_0064FD00 hd; hd.p = 0; Sa_0064FD00 *s = GetSrv_8793EC_0064FD00(); if (s) s->Create(0x3ae4bea3, 0x3ae4beab, &hd.p); G = hd.p; hd.F_00411870_0064FD00(); }
struct B { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct U { virtual bool Qi(unsigned id, B **out); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual unsigned Id(); };
struct Nd_0064FD00 { Nd_0064FD00 *next, *prev; U *val; };
struct L { Nd_0064FD00 *h; void Dtor_00413e60(); };
struct W { V16_0064FD00(wa) V16_0064FD00(wb) V4_0064FD00(wc) V4_0064FD00(wd) virtual void Find(L *l, int *a, int *b, unsigned id, int n); };
struct Svc_0064FD00 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual int Q(int a, int b); };
struct X6_0064FD00 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual int R(int a, int b, int c); };
extern Svc_0064FD00 *g_B43D14_0064FD00;
extern X6_0064FD00 *g_B43D08_0064FD00;
struct S_0064FD00_0064FD00 {
	char unknown_0x00[0x48];
	W *w;
	int F(int a, int b);
};
#pragma code_seg(".text$0064FD00")
int S_0064FD00_0064FD00::F(int a, int b)
{
    L l;
    l.h = 0;
    GETA_0064FD00(g_B207E4_0064FD00)
	Nd_0064FD00 *n = (Nd_0064FD00 *)g_B207E4_0064FD00->Alloc(0xc);
    n->next = n;
    n->prev = n;
    l.h = n;
    Svc_0064FD00 *s = g_B43D14_0064FD00;
    int res = 0;
    if (!s->Q(a, b) || s->Q(a, b) == 0xf || s->Q(b, b) == 0xe)
    {
        int pr[2];
        pr[0] = a;
        pr[1] = b;
        w->Find(&l, pr, pr, 0, -1);
        Nd_0064FD00 *head = l.h;
        Nd_0064FD00 *e = head->next;
        if (e != head)
        {
            do
            {
                U *u = e->val;
                unsigned k = u->Id();
                if (k == 0x278128a0)
                {
                    res = 2;
                }
                else
                {
                    if (k == 0xc772bf98)
                    {
                        B *o;
                        if (u->Qi(0x4a10afc2, &o))
                        {
                            o->Release();
                        }
                        else
                        {
                            res = 3;
                        }
                    }
                }
                u->Release();
                e = e->next;
            }
            while (e != head);
        }
        l.Dtor_00413e60();
        if (res == 0)
        {
            if (g_B43D08_0064FD00->R(a, b, 0))
            {
                res = 2;
            }
        }
    }
    else
    {
        res = 1;
    }
    l.Dtor_00413e60();
    Nd_0064FD00 *h = l.h;
    GETA_0064FD00(g_B207E4_0064FD00)
	g_B207E4_0064FD00->Free(h);
    return res;
}
#pragma code_seg()
