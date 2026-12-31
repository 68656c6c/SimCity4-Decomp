typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
#define out(x,y) do{}while(0)


#include <list>
struct RC_6AA9C0 { virtual void v0(); virtual void AddRef(); virtual void Release(); };
struct AR_6AA9C0 {
    RC_6AA9C0 *p;
    AR_6AA9C0(RC_6AA9C0 *q) : p(q) { if (p) p->AddRef(); }
    AR_6AA9C0(const AR_6AA9C0 &o) : p(o.p) { if (p) p->AddRef(); }
    ~AR_6AA9C0() { if (p) p->Release(); }
};
typedef std::list<AR_6AA9C0> Ls_6AA9C0;
struct TN_6AA9C0 { int a; TN_6AA9C0 *par; TN_6AA9C0 *left; TN_6AA9C0 *right; RC_6AA9C0 *x; int k; };
struct Gd_6AA9C0 {
    char unknown_0x00[0x58];
    TN_6AA9C0 *tree;
    void GetDemolitionUtility(int key, Ls_6AA9C0 *out);
};
#pragma code_seg(".text$006AA9C0")
void Gd_6AA9C0::GetDemolitionUtility(int key, Ls_6AA9C0 *out)
{
    TN_6AA9C0 *h = tree;
    TN_6AA9C0 *n = h->left;
    while (n != h)
    {
        if (n->k == key)
        {
            out->push_back(AR_6AA9C0(n->x));
        }
        TN_6AA9C0 *t = n;
        if (t->right) {
            t = t->right;
            while (t->left) t = t->left;
        } else {
            TN_6AA9C0 *p = t->par;
            while (t == p->right) { t = p; p = t->par; }
            if (t->right != p) t = p;
        }
        n = t;
    }
}
#pragma code_seg()











