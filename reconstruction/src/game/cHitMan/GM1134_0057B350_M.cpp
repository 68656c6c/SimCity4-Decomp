#define V1(a) virtual void a();
#define V4(a) V1(a##0) V1(a##1) V1(a##2) V1(a##3)
#define V16(a) V4(a##0) V4(a##1) V4(a##2) V4(a##3)
struct Sa {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual int Create(unsigned c, unsigned i, void *out); };
struct Sb { virtual void vfn_0x00(); virtual void a1(); virtual void a2(); virtual void *Alloc(int n); virtual void Free(void *p); };
struct Hold { Sb *p; void F_00411870(); };
Sa *__cdecl GetSrv_8793EC();
extern Sb *g_B207E4;
#define GETA(G) if (!G) { Hold hd; hd.p = 0; Sa *s = GetSrv_8793EC(); if (s) s->Create(0x3ae4bea3, 0x3ae4beab, &hd.p); G = hd.p; hd.F_00411870(); }
struct O { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual unsigned Val(); virtual void Seek(unsigned n); };
struct U { virtual bool Qi(unsigned id, O **out); virtual void vfn_0x04(); virtual void Release(); };
struct Nd { Nd *next, *prev; U *val; };
struct L { Nd *h; void Dtor_00413e60(); };
struct X { unsigned a, b, c; void C_005EA080(); void I_004BDF00(); int D_005E95C0(); };
struct Prim {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void Fn8(O *o); };
struct Q { V16(qa) V16(qb) V4(qc) V4(qd) virtual void Find(L *l, int *a, int *b, X *x, int n); };
extern Q *g_B43D0C;
struct S_0057B350 {
	int dummy;
	bool F(int a1, int a2, unsigned a3);
};
#pragma code_seg(".text$0057B350")
bool S_0057B350::F(int a1, int a2, unsigned a3)
{
    L l;
    l.h = 0;
    GETA(g_B207E4)
	Nd *n = (Nd *)g_B207E4->Alloc(0xc);
    n->next = n;
    n->prev = n;
    l.h = n;
    X x;
    x.C_005EA080();
    x.a = 0xa949b8;
    x.b = 0xa949a0;
    x.I_004BDF00();
    int p1[2], p2[2];
    p2[0] = a1;
    p2[1] = a2;
    p1[0] = a1;
    p1[1] = a2;
    g_B43D0C->Find(&l, p2, p1, &x, -1);
    Nd *head = l.h;
    Nd *e = head->next;
    if (e != head)
    {
        do
        {
            U *u = e->val;
            O *o = 0;
            u->Qi(0x69d25c60, &o);
            if (o)
            {
                O * c_23 = o;
                unsigned k = c_23->Val();
                if (k <= a3)
                {
                    c_23->Seek(0);
                    ((Prim *)((char *)this - 8))->Fn8(c_23);
                }
                else
                {
                    c_23->Seek(k - a3);
                }
            }
            u->Release();
            if (o)
            {
                o->Release();
            }
            e = e->next;
        }
        while (e != l.h);
    }
    x.D_005E95C0();
    l.Dtor_00413e60();
    Nd *h = l.h;
    GETA(g_B207E4)
	g_B207E4->Free(h);
    return true;
}
#pragma code_seg()






