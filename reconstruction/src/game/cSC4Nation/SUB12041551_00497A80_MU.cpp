#include "SC4MessageIDs.h"
template <class T> struct W_prmw_00497A80 { T v; W_prmw_00497A80() {} W_prmw_00497A80(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_00497A80 &operator=(T x) { v = x; return *this; } };
struct MS_497_00497A80 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void Unreg(void*, unsigned); };
struct G_497_00497A80 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void F9(); };
struct GV_497_00497A80 { G_497_00497A80** b; G_497_00497A80** e; G_497_00497A80** c; int Erase(G_497_00497A80**, G_497_00497A80**); void clear() { Erase(b, e); } };
struct P_497_00497A80 { void* s; };
void __cdecl Free_497_00497A80(void*);
void __cdecl Del_497_00497A80(void*);
struct MN_497_00497A80 { W_prmw_00497A80<int> color; MN_497_00497A80* parent; MN_497_00497A80* left; MN_497_00497A80* right; int key; P_497_00497A80* val; };
struct Map_497_00497A80 { MN_497_00497A80* head; int count; void Erase(MN_497_00497A80*);
    inline void clear() { if (count) { Erase(head->parent); head->left = head; head->parent = 0; head->right = head; count = 0; } } };
struct Nat_497_00497A80 { void* vt; char l4[8]; bool m0c; char pad_0xd[7]; GV_497_00497A80 v14; int m20; Map_497_00497A80 m24; bool Shutdown(); };
extern MS_497_00497A80* g_497_b43ccc_00497A80;
__forceinline MN_497_00497A80* Next_497_00497A80(MN_497_00497A80* x)
{
    if (x->right) {
        x = x->right;
        while (x->left) x = x->left;
    } else {
        MN_497_00497A80* y = x->parent;
        while (x == y->right) { x = y; y = y->parent; }
        if (x->right != y) x = y;
    }
    return x;
}
#pragma code_seg(".text$00497A80")
bool Nat_497_00497A80::Shutdown()
{
    if (m0c)
    {
        P_497_00497A80 *p;
        m0c = 0;
        MS_497_00497A80* ms = g_497_b43ccc_00497A80;
        if (ms)
        {
            ms->Unreg(l4, kSC4MessagePostCityInit);
            ms->Unreg(l4, kSC4MessagePreCityShutdown);
            ms->Unreg(l4, 0xac3b3fa6);
        }
        v14.b[m20]->F9();
        v14.clear();
        for (MN_497_00497A80* n = m24.head->left; n != m24.head; n = Next_497_00497A80(n))
        {
            p = n->val;
            if (!(!p))
            {
                if (p->s)
                {
                    Free_497_00497A80(p->s);
                }
                Del_497_00497A80(p);
            }
        }
        m24.clear();
    }
    return true;
}
#pragma code_seg()
