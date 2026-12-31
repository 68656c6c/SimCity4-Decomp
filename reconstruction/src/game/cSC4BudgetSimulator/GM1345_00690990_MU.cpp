struct VA690990_00690990 {
    virtual void xaa(); virtual void xab(); virtual void xac(); virtual void xad();
    virtual void xba(); virtual void xbb(); virtual void xbc(); virtual void xbd();
    virtual void xca(); virtual void xcb(); virtual void xcc(); virtual void xcd();
    virtual void xda(); virtual void xdb(); virtual void xdc(); virtual void xdd();
    virtual void ya(); virtual void yb(); virtual void yc(); virtual void yd();
    virtual void z0(); virtual void z1_00690990(); virtual long long G(); };
struct VG690990_00690990 {
    virtual void xaa(); virtual void xab(); virtual void xac(); virtual void xad();
    virtual void xba(); virtual void xbb(); virtual void xbc(); virtual void xbd();
    virtual void xca(); virtual void xcb(); virtual void xcc(); virtual void xcd();
    virtual void xda(); virtual void xdb(); virtual void xdc(); virtual void xdd();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual void z0(); virtual long long G(); };
struct VV690990_00690990 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void ya(); virtual void yb(); virtual void yc(); virtual void yd();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void w0_00690990(); virtual void w1_00690990(); virtual void w2_00690990(); virtual long long G(); };
struct TN690990_00690990 { int c; TN690990_00690990 *par, *left, *right; int key; VV690990_00690990 *x; };
struct LN690990_00690990 { LN690990_00690990 *next; int pad[11]; long long v; };
extern VG690990_00690990 *DAT_00b43d8c_00690990;
struct K690990_00690990 {
	char unknown_0x00[0x24]; VA690990_00690990 *a; char unknown_0x28[0x2c]; TN690990_00690990 *tree; char unknown_0x58[0x728]; LN690990_00690990 *lst;
	long long GetTotalMonthlyExpense();
};
#pragma code_seg(".text$00690990")
long long K690990_00690990::GetTotalMonthlyExpense()
{
    long long s = a->G();
    s += DAT_00b43d8c_00690990->G();
    TN690990_00690990 *h = tree;
    TN690990_00690990 *n = h->left;
    if (n != h)
    do
    {
        s += n->x->G();
        TN690990_00690990 *x = n;
        if (x->right != 0)
        {
            x = x->right;
            while (x->left != 0)
            {
                x = x->left;
            }
        }
        else
        {
            TN690990_00690990 *p = x->par;
            if (x == p->right)
            {
                do
                {
                    x = p;
                    p = p->par;
                }
                while (x == p->right);
            }
            if (x->right != p)
            {
                x = p;
            }
        }
        n = x;
    }
    while (n != tree);
    LN690990_00690990 *l = lst;
    for (LN690990_00690990 *q = l->next; q != l; q = q->next)
    {
        s += q->v;
    }
    return s;
}
#pragma code_seg()




