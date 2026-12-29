//@@block 005D8A00
struct Rel5_005D8A00 { virtual void a0_005D8A00(); virtual void a1_005D8A00(); virtual void Release(); };
struct Ob5b_005D8A00 { virtual void a0_005D8A00(); virtual void a1_005D8A00(); virtual void Release(); char pad_0x4[0x38 - 4]; Rel5_005D8A00 *f38; };
struct N5_005D8A00 { int c; N5_005D8A00 *parent, *left, *right; int key[6]; Ob5b_005D8A00 *o; };
struct It5_005D8A00 {
    N5_005D8A00 *node;
    void inc()
    {
        N5_005D8A00 *n = node;
        if (n->right) {
            n = n->right;
            while (n->left)
                n = n->left;
        } else {
            N5_005D8A00 *y = n->parent;
            while (n == y->right) {
                n = y;
                y = y->parent;
            }
            if (n->right != y)
                n = y;
        }
        node = n;
    }
};
struct Tree5_005D8A00 { N5_005D8A00 *head; unsigned cnt; void Erase_005d82e0_005D8A00(N5_005D8A00 *n);
    void clear() { if (cnt) { Erase_005d82e0_005D8A00(head->parent); head->left = head; head->parent = 0; head->right = head; cnt = 0; } } };
struct Gs_005D8A00 { virtual void a0_005D8A00(); virtual void a1_005D8A00(); virtual void a2(); virtual void a3_005D8A00(); virtual void a4_005D8A00(); virtual void a5_005D8A00(); virtual void S6(void *p, unsigned id); };
Gs_005D8A00 *__cdecl FUN_00913bc3_005D8A00();
struct P5_005D8A00 { virtual void p0_005D8A00(); };
struct A5_005D8A00 { virtual bool F(); };
struct X5_005D8A00 { virtual void x0(); char pad_0xad[0x14]; };
struct B5_005D8A00 { virtual void b0_005D8A00(); };
struct Mgr5_005D8A00 : P5_005D8A00, A5_005D8A00, X5_005D8A00, B5_005D8A00 {
    int f24;
    bool on;
    Tree5_005D8A00 t;
    bool F();
};
#pragma code_seg(".text$005D8A00")
bool Mgr5_005D8A00::F()
{
    if (on)
    {
        N5_005D8A00 *h = t.head;
        It5_005D8A00 it;
        for (it.node = h->left; it.node != h; it.inc())
        {
            Ob5b_005D8A00 *o = it.node->o;
            if (o->f38)
            {
                Rel5_005D8A00 *p = o->f38;
                o->f38 = 0;
                p->Release();
            }
            o->Release();
        }
        t.clear();
        {
            void * a_6 = static_cast<B5_005D8A00 *>(this);
            FUN_00913bc3_005D8A00()->S6(a_6, 0x8acaa95f);
        }
        on = false;
    }
    return true;
}
#pragma code_seg()




