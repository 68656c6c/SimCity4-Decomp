//@@block 0074FB60
struct R74FB60_0074FB60 { virtual void a(); virtual void b(); virtual void Release(); };
struct El74FB60_0074FB60 { int a, b; R74FB60_0074FB60 *p; char pad_0xc[0x4c - 12]; };
struct Nd74FB60_0074FB60 { int c; Nd74FB60_0074FB60 *parent; Nd74FB60_0074FB60 *left; Nd74FB60_0074FB60 *right; char pad_0x10[0x2c - 0x10]; El74FB60_0074FB60 *vb; El74FB60_0074FB60 *ve; };
struct Mp74FB60_0074FB60 { Nd74FB60_0074FB60 *head; unsigned size; long Erase_74F800(Nd74FB60_0074FB60 *n); };
extern Mp74FB60_0074FB60 g74FB60_0074FB60;
inline Nd74FB60_0074FB60 *Next74FB60_0074FB60(Nd74FB60_0074FB60 *x)
{
    if (x->right != 0) {
        x = x->right;
        while (x->left != 0)
            x = x->left;
    } else {
        Nd74FB60_0074FB60 *y = x->parent;
        while (x == y->right) {
            x = y;
            y = y->parent;
        }
        if (x->right != y)
            x = y;
    }
    return x;
}
#pragma code_seg(".text$0074FB60")
void F74FB60_0074FB60()
{
    Nd74FB60_0074FB60 *n = g74FB60_0074FB60.head->left;
    Nd74FB60_0074FB60 *h = g74FB60_0074FB60.head;
    for (; n != h; n = Next74FB60_0074FB60(n))
    {
        El74FB60_0074FB60 *e = n->vb; El74FB60_0074FB60 *en = n->ve;
        for (; e != en; e++)
        {
            if (e->p)
            {
                e->p->Release();
                e->p = 0;
            }
        }
    }
    if (g74FB60_0074FB60.size != 0)
    {
        g74FB60_0074FB60.Erase_74F800(g74FB60_0074FB60.head->parent);
        g74FB60_0074FB60.head->left = g74FB60_0074FB60.head;
        g74FB60_0074FB60.head->parent = 0;
        g74FB60_0074FB60.head->right = g74FB60_0074FB60.head;
        g74FB60_0074FB60.size = 0;
    }
}
#pragma code_seg()

