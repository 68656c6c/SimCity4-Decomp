#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct cIU { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct LNode { LNode *next; LNode *prev; cIU *val; };
struct List { LNode *head; void Clear_00413e60(); };
struct ARC { cIU *p; void Dtor_00424e70(); };
struct cIReg {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void Get(unsigned a, unsigned b, ARC *out); };
cIReg * __cdecl FUN_008793ec();
char __cdecl FUN_0058df10(void *self, cIU *p);
struct cIX2 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void Remove(void *k); };
struct cIX1 { V16 V16 V16 V1 V1 virtual cIX2 *Get(); };
extern cIX1 *DAT_00b43cec;
struct cIMsg {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void Unsub(void *k, unsigned id); };
extern cIMsg *DAT_00b43ccc;
struct Obj69 {
    int vptr; char f4[0xc]; bool f10; char unknown_0x11[3]; cIU *f14; char unknown_0x18[0x28]; List a; List b;
    bool Shutdown();
};
#pragma code_seg(".text$0069D7C0")
bool Obj69::Shutdown()
{
    if (f10) {
        ARC p;
        p.p = 0;
        cIReg *r = FUN_008793ec();
        if (r) r->Get(0xebe0e860, 0xe898ed03, &p);
        FUN_0058df10(this, p.p);
        p.Dtor_00424e70();
        LNode *h = a.head;
        for (LNode *n = h->next; n != h; n = n->next) n->val->Release();
        a.Clear_00413e60();
        h = b.head;
        for (LNode *n2 = h->next; n2 != h; n2 = n2->next) n2->val->Release();
        b.Clear_00413e60();
        cIX2 *x = DAT_00b43cec->Get();
        if (x) x->Remove(f4);
        if (f14) {
            cIU *t = f14;
            f14 = 0;
            t->Release();
        }
        cIMsg *m = DAT_00b43ccc;
        if (m) {
            m->Unsub(f4, 0xe8bda2e7);
            m->Unsub(f4, kSC4MessageInsertOccupant);
            m->Unsub(f4, kSC4MessageRemoveOccupant);
        }
        f10 = false;
    }
    return true;
}
#pragma code_seg()
