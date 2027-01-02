#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct W {
    V1 virtual void s1(); virtual void s2(); virtual W *s3(); V1 V1 V1 virtual void s7(void *);
    V1 V1 V1 V1 V1 V1 virtual void s14(W *); V4 V4 V4 V1 virtual void s28(int);
    V4 V1 V1 virtual W *s35(int); V4 V1 virtual int s41(); virtual int s42(); virtual int s43(); virtual int s44();
    V4 V1 V1 V1 V1 V1 V1 virtual void s55(int, int, int, int);
    V16 V4 V4 V4 V1 V1 virtual void s86(W *);
};
struct RegO {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual W *s7(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual int s11(); virtual int s12(); };
struct Itm { int a, b, m8; };
struct Tbl { Itm *FUN_004b5d10(int); };
struct Svc { V16 V16 V16 V1 virtual Tbl *s49(); };
struct Root { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void *s3(); };
struct Com { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char s3(unsigned, unsigned, W **); };
struct Msg {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void s5(void *, unsigned); };
struct Key { unsigned a, b, c; };
extern RegO *DAT_00b20e88;
extern Svc *DAT_00b43c94;
extern Msg *DAT_00b43ccc;
Root *FUN_00913c46();
Com *FUN_0090ddf1();
char FUN_005f9480(Key *, void *, unsigned, unsigned, W **);
__forceinline void clr(W **r) { W *t = *r; if (t) { *r = 0; t->s2(); } }
struct cSC4TutorialUIWinProc_00443E60 {
    int p[4]; W *m10; W *m14; int m18; W *m1c; W *m20; int p2[3]; int m30; int p3[2]; int m3c; int m40; W *m44;
    char FUN_00443090();
    char FUN_00441b50(unsigned, unsigned, W **);
    void FUN_004439f0();
    void Init();
};
#pragma code_seg(".text$00443E60")
void cSC4TutorialUIWinProc_00443E60::Init()
{
    Key key;
    key.a = 0; key.b = 0x96a006b0; key.c = 0xa2dd355;
    Root *root = FUN_00913c46();
    W **r = &m10;
    clr(r);
    if (FUN_005f9480(&key, root->s3(), 0x4a35b0f2, 0x5386d516, r)) {
        (*r)->s7(this ? (char *)this + 8 : 0);
        W *nw = DAT_00b20e88->s7();
        W *old = m44;
        if (nw != old) {
            if (nw) nw->s1();
            m44 = nw;
            if (old) old->s2();
        }
        W *w1 = (*r)->s3();
        W *w2 = (*r)->s3();
        int h = w1->s44();
        int wd = w2->s43();
        m3c = wd;
        m40 = h;
        RegO *reg = DAT_00b20e88;
        Tbl *tb = DAT_00b43c94->s49();
        int k = tb->FUN_004b5d10(reg->s12())->m8 - 1;
        m30 = reg->s11() + k;
        if (FUN_00443090() && *r) {
            W *ch = (*r)->s3()->s35(0xa35f767);
            if (ch) {
                Com *com = FUN_0090ddf1();
                W **q = &m14;
                clr(q);
                if (com->s3(0xaa12e5f5, 0x4a11fd4a, q)) {
                    W *w = (*q)->s3();
                    w->s55(0, 0, ch->s41(), ch->s42());
                    (*q)->s28(0x40);
                    ch->s14((*q)->s3());
                    W *t10 = m10;
                    W *z = (*q)->s3();
                    z->s86(t10->s3());
                }
            }
        }
    }
    clr(&m1c);
    FUN_00441b50(0xa41be3e, 0xa41c7b2, &m1c);
    clr(&m20);
    FUN_00441b50(0xa41be3f, 0xa41c7b3, &m20);
    Msg *g = DAT_00b43ccc;
    if (g) {
        g->s5(this ? (char *)this + 0xc : 0, kSC4MessageZoningChange);
        g->s5(this ? (char *)this + 0xc : 0, kSC4MessageInsertOccupant);
        g->s5(this ? (char *)this + 0xc : 0, 0xe94671eb);
        g->s5(this ? (char *)this + 0xc : 0, 0x894671f6);
        g->s5(this ? (char *)this + 0xc : 0, kSC4MessageSimNewMonth);
        g->s5(this ? (char *)this + 0xc : 0, kSC4MessageRemoveOccupant);
        g->s5(this ? (char *)this + 0xc : 0, 0xe8bda2e7);
    }
    FUN_004439f0();
}
#pragma code_seg()








