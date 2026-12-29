//@@block 004190B0
#include <map>
#include <set>
struct L1319k_004190B0 { virtual void v0_004190B0(); virtual void v1_004190B0(); virtual void v2_004190B0(); virtual void v3(); virtual void v4(); virtual void v5_004190B0(); virtual void v6_004190B0(); virtual void v7_004190B0(); virtual void v8_004190B0(); virtual void v9_004190B0(); virtual void v10_004190B0(); virtual void v11_004190B0(); virtual void v12_004190B0(); virtual void v13_004190B0(); virtual void v14_004190B0(); virtual void v15_004190B0(); virtual void v16_004190B0(); virtual void v17_004190B0(); virtual void On(long a, long b); };
struct N1319k_004190B0 {
    int c0; N1319k_004190B0 *parent, *left, *right; L1319k_004190B0 *val;
    N1319k_004190B0 *Next() {
        N1319k_004190B0 *x = this;
        if (x->right != 0) {
            x = x->right;
            while (x->left != 0) x = x->left;
        } else {
            N1319k_004190B0 *y = x->parent;
            while (x == y->right) { x = y; y = x->parent; }
            if (x->right != y) x = y;
        }
        return x;
    }
};
struct In1319k_004190B0 { N1319k_004190B0 *head; };
typedef std::map<long, In1319k_004190B0> M1319k_004190B0;
struct O1319k_004190B0 {
    char pad_0xad[0x68];
    M1319k_004190B0 map;
    bool PushEvent(long a, long b);
};
#pragma code_seg(".text$004190B0")
bool O1319k_004190B0::PushEvent(long a, long b)
{
    M1319k_004190B0::iterator it = map.find(a);
    if (it != map.end()) {
        for (N1319k_004190B0 *n = (*it).second.head->left; n != (*it).second.head; n = n->Next())
            n->val->On(a, b);
    }
    return true;
}
#pragma code_seg()


