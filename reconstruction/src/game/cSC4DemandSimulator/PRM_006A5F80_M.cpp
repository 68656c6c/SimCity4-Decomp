struct Ob6A5F80 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual float V8();
    virtual float V9();
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual int Kind();
};
struct Nd6A5F80 { int c; Nd6A5F80 *parent, *left, *right; int key; Ob6A5F80 *o; };
struct M6A5F80 { Nd6A5F80 *head; unsigned cnt; void Erase(Nd6A5F80 *n); int *Idx(int *k); };
struct T6A5F80 { char unknown_0x00[0x50]; Nd6A5F80 *head; void GetLocalPopulationSummary(M6A5F80 *m); };
#pragma code_seg(".text$006A5F80")
void T6A5F80::GetLocalPopulationSummary(M6A5F80 *m)
{
    if (m->cnt)
    {
        m->Erase(m->head->parent);
        m->head->left = m->head;
        m->head->parent = 0;
        m->head->right = m->head;
        m->cnt = 0;
    }
    for (Nd6A5F80 *n = head->left; n != head;)
    {
        Ob6A5F80 *o = n->o;
        {
            int key = n->key;
            int *kp = &key;
            switch (o->Kind())
            {
                case 1:
                {
                    int *d = m->Idx(kp);
                    *d = (int)o->V8();
                    break;
                }
                case 2:
                {
                    int *d = m->Idx(kp);
                    *d = (int)o->V9();
                    break;
                }
            }
        }
        Nd6A5F80 *it = n;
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
            Nd6A5F80 *p = n->parent;
            while (it == p->right)
            {
                it = p;
                p = it->parent;
            }
            if (it->right != p)
            {
                it = p;
            }
        }
        n = it;
    }
}
#pragma code_seg()
