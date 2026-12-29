//@@block 00553780
void __fastcall FUN_00553780(int arg1, int _edx, int *arg2);
int FUN_0090cf54(...);

#pragma code_seg(".text$00553780")
struct I_553 { virtual void v0(); virtual void AddRef(); virtual void Release(); };
struct E_553 { I_553 *p; int a; char b; };
struct It_553 { E_553 *cur; E_553 *first; E_553 *last; E_553 **node;
    void Setnode(E_553 **n) { node = n; first = *n; last = first + 10; } };
struct D_553 { char pad_0xad[0x10]; It_553 fin; E_553 **map; unsigned msize; void M8ec5b0(int, int); };
void __fastcall FUN_00553780(D_553 *d, int _edx, E_553 *v)
{
    E_553 t;
    t.p = v->p;
    if (t.p) t.p->AddRef();
    t.a = v->a;
    t.b = v->b;
    if ((unsigned)(d->msize - (d->fin.node - d->map)) < 2)
        d->M8ec5b0(1, 0);
    d->fin.node[1] = (E_553 *)FUN_0090cf54(0x78);
    E_553 *c = d->fin.cur;
    if (c)
    {
        c->p = t.p;
        if (t.p) t.p->AddRef();
        c->a = t.a;
        c->b = t.b;
    }
    d->fin.Setnode(d->fin.node + 1);
    d->fin.cur = d->fin.first;
    if (t.p) t.p->Release();
}
#pragma code_seg()






