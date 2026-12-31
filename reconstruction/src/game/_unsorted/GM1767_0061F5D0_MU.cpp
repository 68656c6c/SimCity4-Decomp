struct Obj_0061F5D0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40();
    virtual void Notify(int, int); };
struct RbNode_0061F5D0 { int color; RbNode_0061F5D0* parent; RbNode_0061F5D0* left; RbNode_0061F5D0* right; Obj_0061F5D0* key; };
struct RbMap_0061F5D0 { RbNode_0061F5D0* hdr; };
__forceinline void RbInc_0061F5D0(RbNode_0061F5D0*& n)
{
  if (n->right != 0) {
    n = n->right;
    while (n->left != 0) n = n->left;
  } else {
    RbNode_0061F5D0* p = n->parent;
    while (n == p->right) { n = p; p = p->parent; }
    if (n->right != p) n = p;
  }
}
#pragma code_seg(".text$0061F5D0")
void FUN_0061f5d0_0061F5D0(RbMap_0061F5D0* ma, RbMap_0061F5D0* mb)
{
    RbNode_0061F5D0* a = ma->hdr;
    RbNode_0061F5D0* b = mb->hdr;
    RbNode_0061F5D0* i = a->left;
    RbNode_0061F5D0* j = b->left;
    while (!(i == a || j == b))
    {
        Obj_0061F5D0* ki = i->key;
        Obj_0061F5D0* kj = j->key;
        if (kj > ki)
        {
            ki->Notify(0, 0);
            RbInc_0061F5D0(i);
        }
        else
        {
            if (kj < ki)
            {
                kj->Notify(5, 0);
                RbNode_0061F5D0* t = j;
                RbInc_0061F5D0(t);
                j = t;
            }
            else
            {
                RbInc_0061F5D0(i);
                RbNode_0061F5D0* t = j;
                RbInc_0061F5D0(t);
                j = t;
            }
        }
    }
    while (i != a)
    {
        i->key->Notify(0, 0);
        RbInc_0061F5D0(i);
    }
    while (j != b)
    {
        j->key->Notify(5, 0);
        RbNode_0061F5D0* t = j;
        RbInc_0061F5D0(t);
        j = t;
    }
}
#pragma code_seg()




