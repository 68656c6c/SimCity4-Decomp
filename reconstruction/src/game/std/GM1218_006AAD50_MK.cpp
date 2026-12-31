#include <vector>
struct O1 { virtual void vfn_0x00(); virtual void AddRef(); };
struct TN1 { int col; TN1* parent; TN1* left; TN1* right; int key; O1* val; };
__forceinline TN1* inc1(TN1* n)
{
    if (n->right) { n = n->right; while (n->left) n = n->left; }
    else
    {
        TN1* p = n->parent;
        while (n == p->right) { n = p; p = p->parent; }
        if (n->right != p) n = p;
    }
    return n;
}
struct C1 { char unknown_0x00[0x4c]; TN1* hdr; unsigned cnt; void F(std::vector<O1*>* v); };
#pragma code_seg(".text$006AAD50")
void C1::F(std::vector<O1*>* v)
{
    v->clear();
    v->reserve(cnt);
    TN1* h = hdr;
    for (TN1* n = h->left; n != h; n = inc1(n))
    {
        O1* x = n->val;
        x->AddRef();
        v->push_back(x);
    }
}
#pragma code_seg()



