//@@block 005C0E30
struct P337a { virtual void v0(); virtual void v1(); virtual void v2(); };
struct P337b { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void *p); };
struct P337c { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual bool v4(void *p, int z); };
struct P337d { char pad[0x10]; P337a a; };
struct P337 { char pad[0x1c]; P337b *b; P337c *c; char pad2[4]; P337d *d; bool Go(); };
#pragma code_seg(".text$005C0E30")
bool P337::Go()
{
    struct { int id; P337 *o; int x; int y; } k;
    P337a *pa = &d->a;
    bool r = false;
    k.id = 0x87163754;
    k.x = 0;
    k.y = 0;
    k.o = this;
    pa->v1();
    if (b)
    {
        b->v3(&k);
        r = true;
    }
    if (c)
    {
        // codegen-only: the three branches. All of them do the same and cl merges them into one 'mov bl, 1' behind the
        // call. That the return value of this call is tested, and that slot 4 returns bool, is inferred: a single
        // 'r = true' is moved in front of the call.
        if (c->v4(&k, 0))
            r = true;
        else if (!r)
            r = true;
        else
            r = true;
    }
    pa->v2();
    return r;
}
#pragma code_seg()


// submitted: 68656c6c; model claude-opus-5-6
