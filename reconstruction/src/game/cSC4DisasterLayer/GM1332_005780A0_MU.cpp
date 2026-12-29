//@@block 005780A0
struct Ref_005780A0 { virtual void v0_005780A0(); virtual void v1_005780A0(); virtual void Rel(); virtual void v3(); virtual void Fn(); };
struct N { int color; N *parent, *left, *right; int key; Ref_005780A0 *obj; };
struct Tree_005780A0 { N *head; int size; void Erase(N *root); void Clear() { if (size != 0) { Erase(head->parent); head->left = head; head->parent = 0; head->right = head; size = 0; } } };
struct Outer_005780A0 { char pad_0xad[0x3c]; char dirty; char pad_0x3d[0xb0 - 0x3d]; Tree_005780A0 t; void Base(); bool Shutdown(); };
#pragma code_seg(".text$005780A0")
bool Outer_005780A0::Shutdown()
{
    if (dirty)
    {
    dirty = 0;
    ((Outer_005780A0*)((char*)this - 8))->Base();
    N *h = t.head;
    N *n = h->left;
    while (n != h)
    {
        Ref_005780A0 *o = n->obj;
        o->Fn();
        o->Rel();
        N *it = n;
        if (n->right)
        {
            it = n->right;
            while (it->left)
            {
                it = it->left;
            }
        }
        else
        {
            N * c_3 = n->parent;
            N *p = c_3;
            while (it == p->right)
            {
                it = p;
                p = p->parent;
            }
            if (it->right != p)
            {
                it = p;
            }
        }
        n = it;
    }
    t.Clear();
    }
    return true;
}
#pragma code_seg()









