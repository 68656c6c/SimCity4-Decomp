#include "SC4MessageIDs.h"
typedef unsigned int uint;
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Q { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void s7(void*); };
struct W {
    virtual char QI(uint, Q**); virtual void AddRef(); virtual void Release();
    V4 V4 virtual W* s11();
    V16 V4 virtual void s32(uint, void*, W*); V1 virtual W* s34(uint); virtual W* s35(uint);
    V16 V16 virtual void s68(int, int); V1 virtual void s70();
    V4 V4 V4 V1 V1 V1 virtual void s86(W*);
};
struct M {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void s5(void*, uint); };
extern M* DAT_00b43ccc;
void FUN_0076b5d0();
struct View {
    int vt; int f4; int f8; char init; int f10; int f14; W* w18; W* w1c; W* w20;
    void SetTimeScale_0076C910(int);
    char Init_0076CA60();
};
#pragma code_seg(".text$0076CA60")
char View::Init_0076CA60()
{
    Q* q;
    if (!init) {
        {
            W* c = w18->s11();
            W* a = c->s34(0x8a8b5b72);
            W* old = w1c;
            if (a != old) {
                if (a) a->AddRef();
                w1c = a;
                if (old) old->Release();
            }
            W* b = c->s34(0x8a8b5b71);
            W* old2 = w20;
            if (b != old2) {
                if (b) b->AddRef();
                w20 = b;
                if (old2) old2->Release();
            }
            SetTimeScale_0076C910(0);
            w1c->s70();
            w20->s70();
        }
        if (w18->QI(0x5386d516, &q)) {
            q->s7(&f4);
            q->Release();
        }
        if (w1c->QI(0x5386d516, &q)) {
            q->s7(&f4);
            q->Release();
        }
        if (w20->QI(0x5386d516, &q)) {
            q->s7(&f4);
            q->Release();
        }
        w18->s68(0x800, 0);
        w1c->s68(0x800, 0);
        w20->s68(0x800, 0);
        DAT_00b43ccc->s5(this, kSC4MessageSimNewMonth);
        init = 1;
    }
    w1c->s35(0xa8b7e01)->s86(w18);
    w20->s35(0xa8b7e00)->s86(w18);
    w1c->s35(0xca8b82f9)->s86(w18);
    w20->s35(0xca8b82f9)->s86(w18);
    W* z = w18->s35(0xaa9244b6);
    if (z) z->s32(0x22ba0121, (void*)FUN_0076b5d0, w18);
    return 1;
}
#pragma code_seg()


