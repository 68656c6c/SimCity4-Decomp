#include "cRZTimer.h"
struct TNode_00577AF0 { char _0[4]; TNode_00577AF0 *parent; TNode_00577AF0 *left; TNode_00577AF0 *right; char _10[4]; cRZTimer *t; };
struct IA {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60();
    virtual unsigned f64(); };
struct IB_00577AF0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual unsigned f68(); };
extern IA *g_b43d78_00577AF0;
extern IB_00577AF0 *g_b43d98_00577AF0;
__forceinline TNode_00577AF0 *nx_00577AF0(TNode_00577AF0 *n) {
    if (n->right != 0) {
        n = n->right;
        while (n->left != 0) n = n->left;
    } else {
        TNode_00577AF0 *y = n->parent;
        while (n == y->right) { n = y; y = y->parent; }
        if (n->right != y) n = y;
    }
    return n;
}
struct Lay_00577AF0 {
    char _0[0x10];
    TNode_00577AF0 *h10;
    char _14[8];
    TNode_00577AF0 *h1c;
    char _20[8];
    cRZTimer t;
    char _29[0xac - 0x29 - 0x17];
    float fac;
    float fb0;
    void F();
};
#pragma code_seg(".text$00577AF0")
void Lay_00577AF0::F() {
    t.Stop();
    float tmp = 0, sum1 = 0, sum2 = 0, own = 0;
    t.GetElapsedTime(&own);
    TNode_00577AF0 *n = h10->left;
    if (n != h10) {
        do {
            cRZTimer *e = n->t;
            e->Stop();
            e->GetElapsedTime(&tmp);
            sum1 += tmp;
            n = nx_00577AF0(n);
        } while (n != h10);
    }
    n = h1c->left;
    if (n != h1c) {
        do {
            cRZTimer *e = n->t;
            e->Stop();
            e->GetElapsedTime(&tmp);
            sum2 += tmp;
            n = nx_00577AF0(n);
        } while (n != h1c);
    }
    if (g_b43d78_00577AF0 && g_b43d98_00577AF0) {
        unsigned a = g_b43d78_00577AF0->f64();
        unsigned b = g_b43d98_00577AF0->f68();
        if (a) fac = sum1 / ((float)a * own);
        else fac = 0;
        if (b) {
            fb0 = sum2 / ((float)b * own);
            return;
        }
        fb0 = 0;
    }
}
#pragma code_seg()



