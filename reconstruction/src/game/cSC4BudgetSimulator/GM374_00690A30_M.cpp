struct VB00690A30_00690A30 {
    virtual void aaa(); virtual void aab(); virtual void aac(); virtual void aad();
    virtual void aba(); virtual void abb(); virtual void abc(); virtual void abd();
    virtual void aca(); virtual void acb(); virtual void acc(); virtual void acd();
    virtual void ada(); virtual void adb(); virtual void adc(); virtual void add();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void p0(); virtual void p1(); virtual void p2(); virtual long long Get(); };
struct VC00690A30_00690A30 {
    virtual void aaa(); virtual void aab(); virtual void aac(); virtual void aad();
    virtual void aba(); virtual void abb(); virtual void abc(); virtual void abd();
    virtual void aca(); virtual void acb(); virtual void acc(); virtual void acd();
    virtual void ada(); virtual void adb(); virtual void adc(); virtual void add();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual long long Get(); };
struct VD00690A30_00690A30 {
    virtual void aaa(); virtual void aab(); virtual void aac(); virtual void aad();
    virtual void aba(); virtual void abb(); virtual void abc(); virtual void abd();
    virtual void aca(); virtual void acb(); virtual void acc(); virtual void acd();
    virtual void ada(); virtual void adb(); virtual void adc(); virtual void add();
    virtual long long Get(); };
struct N00690A30_00690A30 { int c; N00690A30_00690A30 *parent; N00690A30_00690A30 *left; N00690A30_00690A30 *right; int key; VD00690A30_00690A30 *val; };
extern VC00690A30_00690A30 *DAT_00b43d8c;
struct W00690A30_00690A30 {
    virtual void aaa(); virtual void aab(); virtual void aac(); virtual void aad();
    virtual void aba(); virtual void abb(); virtual void abc(); virtual void abd();
    virtual void aca(); virtual void acb(); virtual void acc(); virtual void acd();
    virtual void ada(); virtual void adb(); virtual void adc(); virtual void add();
    virtual void p0(); virtual void p1(); virtual long long Get(int i);
    char unknown_0x04[0x20]; VB00690A30_00690A30 *b; char unknown_0x28[0x2c]; N00690A30_00690A30 *hdr;
    long long GetTotalMonthlyIncome();
};
#pragma code_seg(".text$00690A30")
long long W00690A30_00690A30::GetTotalMonthlyIncome()
{
    long long sum = 0;
    for (int i = 0; i < 12; i++) sum += Get(i);
    sum += b->Get();
    sum += DAT_00b43d8c->Get();
    N00690A30_00690A30 *h = hdr;
    N00690A30_00690A30 *n = h->left;
    while (n != h) {
        sum += n->val->Get();
        N00690A30_00690A30 *x = n;
        if (x->right) {
            x = x->right;
            while (x->left) x = x->left;
        } else {
            N00690A30_00690A30 *y = x->parent;
            while (x == y->right) { x = y; y = y->parent; }
            if (x->right != y) x = y;
        }
        n = x;
        h = hdr;
    }
    return sum;
}
#pragma code_seg()
