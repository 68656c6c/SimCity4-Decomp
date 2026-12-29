//@@block 00703080
template <class T> struct W_prmw_00703080 { T v; W_prmw_00703080() {} W_prmw_00703080(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_00703080 &operator=(T x) { v = x; return *this; } };
struct G165_Obj_00703080_00703080 {
    virtual void v0_00703080(); virtual void v1_00703080(); virtual void v2_00703080(); virtual void v3(); virtual void v4();
    virtual void v5_00703080(); virtual void v6_00703080(); virtual void v7_00703080(); virtual void v8_00703080(); virtual void v9_00703080();
    virtual bool Match(unsigned a, bool b);
};
struct G165_Nd_00703080_00703080 {
    W_prmw_00703080<int> color; G165_Nd_00703080_00703080 *parent, *left, *right;
    int k; W_prmw_00703080<unsigned char> flag; char pad_0xad[3];
    G165_Obj_00703080_00703080 obj;
};
struct G165_Tr_00703080_00703080 { G165_Nd_00703080_00703080 *head; int a, b; };
struct G165_S_00703080_00703080 {
    char pad_0xad[0x114];
    G165_Tr_00703080_00703080 t[11];
    bool GetEnabled(unsigned a);
};
inline G165_Nd_00703080_00703080 *Inc_00703080_00703080(G165_Nd_00703080_00703080 *n)
{
    if (n->right != 0)
    {
        n = n->right;
        while (n->left != 0)
            n = n->left;
    }
    else
    {
        G165_Nd_00703080_00703080 *y = n->parent;
        while (n == y->right)
        {
            n = y;
            y = y->parent;
        }
        if (n->right != y)
            n = y;
    }
    return n;
}
#pragma code_seg(".text$00703080")
bool G165_S_00703080_00703080::GetEnabled(unsigned a)
{
    for (int i = 0; i < 11; i++)
    {
        G165_Tr_00703080_00703080 &tr = t[i];
        for (G165_Nd_00703080_00703080 *x = tr.head->left; x != tr.head; x = Inc_00703080_00703080(x))
        {
            if (x->obj.Match(a, 0) && x->flag)
                return true;
        }
    }
    return false;
}
#pragma code_seg()



