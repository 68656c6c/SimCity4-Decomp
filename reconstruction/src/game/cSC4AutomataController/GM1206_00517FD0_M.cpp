//@@block 00517FD0
#define D1(n) virtual void n();
#define D4(n) D1(n##a) D1(n##b) D1(n##c) D1(n##d)
struct St_00517FD0 {
    D4(a) D1(b) D1(c) D1(d)
    virtual void V7(int a); D1(e) virtual void V9(int a); D1(f) D1(g) virtual void V12(int a);
    virtual void V13(void *a); virtual void V14(); virtual void V15(void *a); D1(h) D1(i) virtual bool V18();
};
struct Nd_00517FD0 { Nd_00517FD0 *next, *prev; void *val; };
struct Str_00517FD0 { void *vt; char *b; char *e; char *c; int f; };
extern char VT_00517FD0[];
void __cdecl W_005D99A0(St_00517FD0 *s, void *p);
void __cdecl W_005DA580(St_00517FD0 *s, void *p);
void *__cdecl Alloc_0090CF54(unsigned n);
void __cdecl Free_0090CF63(void *p);
struct S_00517FD0 {
    int p0;
    int f4;
    void *f8;
    char *fc;
    char f10[0x38 - 0x10];
    int f38, f3c;
    Nd_00517FD0 *f40;
    int f44;
    char pad_0x48[0x4c - 0x48];
    int f4c, f50;
    long Write(St_00517FD0 *s);
};
#pragma code_seg(".text$00517FD0")
long S_00517FD0::Write(St_00517FD0 *s)
{
    s->V7(5);
    W_005D99A0(s, f8);
    if (fc)
    {
        s->V15(fc + 4);
    }
    else
    {
        Str_00517FD0 t;
        t.b = 0;
        t.e = 0;
        t.c = 0;
        char *p = (char *)Alloc_0090CF54(8);
        t.b = p;
        t.e = p;
        t.c = p + 8;
        *p = 0;
        t.vt = VT_00517FD0;
        t.f = 0;
        s->V15(&t);
        t.vt = VT_00517FD0;
        if (t.b)
        {
            Free_0090CF63(t.b);
        }
    }
    St_00517FD0 * c_432 = s;
    W_005DA580(c_432, f10);
    c_432->V12(f4c);
    c_432->V12(f50);
    c_432->V9(f38);
    c_432->V9(f3c);
    c_432->V9(f44);
    Nd_00517FD0 *h = f40;
    for (Nd_00517FD0 *n = h->next; n != f40; n = n->next)
    {
        W_005D99A0(c_432, n->val);
    }
    return !c_432->V18();
}
#pragma code_seg()




