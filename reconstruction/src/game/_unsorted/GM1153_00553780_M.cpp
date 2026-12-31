void *RZSTLAlloc(unsigned size);

#pragma code_seg(".text$00553780")
struct I_553 { virtual void v0(); virtual void AddRef(); virtual void Release(); };
struct E_553 { I_553 *p; int a; char b; };
struct It_553 { E_553 *cur; E_553 *first; E_553 *last; E_553 **node;
    void Setnode(E_553 **n) { node = n; first = *n; last = first + 10; } };
struct D_553 { char unknown_0x00[0x10]; It_553 fin; E_553 **map; unsigned msize; void M8ec5b0(int, int); void FUN_00553780(E_553 *v); };
void D_553::FUN_00553780(E_553 *v)
{
    E_553 t;
    t.p = v->p;
    if (t.p) t.p->AddRef();
    t.a = v->a;
    t.b = v->b;
    if ((unsigned)(msize - (fin.node - map)) < 2)
        M8ec5b0(1, 0);
    fin.node[1] = (E_553 *)RZSTLAlloc(0x78);
    E_553 *c = fin.cur;
    if (c)
    {
        c->p = t.p;
        if (t.p) t.p->AddRef();
        c->a = t.a;
        c->b = t.b;
    }
    fin.Setnode(fin.node + 1);
    fin.cur = fin.first;
    if (t.p) t.p->Release();
}
#pragma code_seg()






