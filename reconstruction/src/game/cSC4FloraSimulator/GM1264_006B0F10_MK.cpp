//@@block 006B0F10
#include <vector>
struct G236N_006B0F10 { int pad0; G236N_006B0F10 *parent; G236N_006B0F10 *left; G236N_006B0F10 *right; unsigned val; };
extern G236N_006B0F10 *DAT_00b4905c;
__forceinline G236N_006B0F10* G1264inc_006B0F10(G236N_006B0F10* n)
{
    if (n->right) { n = n->right; while (n->left) n = n->left; }
    else
    {
        G236N_006B0F10* p = n->parent;
        while (n == p->right) { n = p; p = p->parent; }
        if (n->right != p) n = p;
    }
    return n;
}
struct cSC4FloraSimulator_006B0F10 { void GetAllFloraFamilyTypes(std::vector<unsigned long>* v); };
#pragma code_seg(".text$006B0F10")
void cSC4FloraSimulator_006B0F10::GetAllFloraFamilyTypes(std::vector<unsigned long>* v)
{
    v->clear();
    G236N_006B0F10* n = DAT_00b4905c->left;
    G236N_006B0F10* h = DAT_00b4905c;
    for (; n != h; n = G1264inc_006B0F10(n))
    {
        unsigned long x = n->val;
        v->push_back(x);
    }
}
#pragma code_seg()





