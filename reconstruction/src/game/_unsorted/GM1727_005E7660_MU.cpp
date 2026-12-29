//@@block 005E7660
extern "C" int __cdecl G221_stricmp_005E7660_005E7660(const char*, const char*);
struct G221Nm_005E7660_005E7660 { virtual void d0_005E7660(); virtual void d1_005E7660(); virtual void d2_005E7660(); virtual void d3_005E7660(); virtual void d4_005E7660(); virtual const char* Name(); };
struct G221Tgt_005E7660_005E7660 { virtual void d0_005E7660(); virtual void d1_005E7660(); virtual void d2_005E7660(); virtual void Go(int a); };
struct G221K_005E7660_005E7660 { virtual void d0_005E7660(); virtual void d1_005E7660(); virtual void d2_005E7660(); virtual void d3_005E7660(); virtual void d4_005E7660(); virtual const char* Name(); };
struct G221Nd_005E7660_005E7660 { int color; G221Nd_005E7660_005E7660 *parent, *left, *right; int pad[5]; G221Tgt_005E7660_005E7660* tgt; int pad2; G221K_005E7660_005E7660 key; };
struct G221_005E7660_005E7660 {
    virtual void d0_005E7660(); virtual void d1_005E7660(); virtual void d2_005E7660(); virtual void d3_005E7660(); virtual void d4_005E7660(); virtual void d5_005E7660(); virtual void d6_005E7660(); virtual void d7_005E7660(); virtual void d8_005E7660(); virtual G221Tgt_005E7660_005E7660* Make(G221Nm_005E7660_005E7660* a, G221Nm_005E7660_005E7660* b);
    int pad; G221Nd_005E7660_005E7660* head;
    bool Start(G221Nm_005E7660_005E7660* n, int a, bool create);
};
#pragma code_seg(".text$005E7660")
bool G221_005E7660_005E7660::Start(G221Nm_005E7660_005E7660* n, int a, bool create)
{
    G221Nd_005E7660_005E7660* c_318 = head;
    G221Nd_005E7660_005E7660* h = c_318;
    G221Nd_005E7660_005E7660* it = h->left;
    bool found = false;
    G221Nd_005E7660_005E7660* c_236 = it;
    if (c_236 != h)
    {
        do
        {
            G221Tgt_005E7660_005E7660* t = it->tgt;
            if ((t))
            {
                if (0 == G221_stricmp_005E7660_005E7660(it->key.Name(), n->Name()))
                {
                    t->Go(a);
                    found = true;
                }
            }
            G221Nd_005E7660_005E7660* n2 = it;
            G221Nd_005E7660_005E7660* r = it->right;
            if (it->right != 0)
            {
                n2 = r;
                while (n2->left != 0)
                    n2 = n2->left;
            }
            else
            {
                G221Nd_005E7660_005E7660* p = it->parent;
                if (n2 == p->right)
                {
                    do
                    {
                        n2 = p;
                        p = (*(G221Nd_005E7660_005E7660 * *)&n2->parent);
                    }
                    while (n2 == p->right);
                }
                if (n2->right != p)
                {
                    n2 = p;
                }
            }
            it = n2;
        }
        while (it != h);
        if (found)
        {
            return found;
        }
    }
    if (create)
    {
        G221Tgt_005E7660_005E7660* t = Make(n, n);
        {
            if (t)
            {
                t->Go(a);
                create = true;
            }
            else
            {
                create = found;
            }
            return create;
        }
    }
    else
    {
        return found;
    }
}
#pragma code_seg()

