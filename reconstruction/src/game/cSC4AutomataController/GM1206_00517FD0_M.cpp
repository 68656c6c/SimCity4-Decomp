struct St_00517FD0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void b(); virtual void c(); virtual void d();
    virtual void V7(int a); virtual void e(); virtual void V9(int a); virtual void f(); virtual void vfn_0x2c(); virtual void V12(int a);
    virtual void V13(void *a); virtual void V14(); virtual void V15(void *a); virtual void h(); virtual void vfn_0x44(); virtual bool V18();
};
struct Nd_00517FD0 { Nd_00517FD0 *next, *prev; void *val; };
struct Str_00517FD0 { void *vt; char *b; char *e; char *c; int f; };
extern char VT_00517FD0[];
void __cdecl W_005D99A0(St_00517FD0 *s, void *p);
void __cdecl W_005DA580(St_00517FD0 *s, void *p);
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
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
        char *p = (char *)RZSTLAlloc(8);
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
            RZSTLFree(t.b);
        }
    }
    W_005DA580(s, f10);
    s->V12(f4c);
    s->V12(f50);
    s->V9(f38);
    s->V9(f3c);
    s->V9(f44);
    Nd_00517FD0 *h = f40;
    for (Nd_00517FD0 *n = h->next; n != f40; n = n->next)
    {
        W_005D99A0(s, n->val);
    }
    return !s->V18();
}
#pragma code_seg()




