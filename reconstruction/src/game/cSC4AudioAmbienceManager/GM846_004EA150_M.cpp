#include "cRZTimer.h"
#include "RandomIterator.h"
struct Snd {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60();
    virtual void Play25(void*); virtual void vfn_0x68(); virtual void Stop27(); };
struct Node { Node* next; Node* prev; Snd* v; };
struct AM {
    char pad_u1[0x2c]; Node* m2c; char pad_0x30[0x20]; char m50; char pad_0x51[0x1b]; int m6c, m70, m74, m78;
    char pad_0x7c[0x10]; int m8c; char pad_0x90[0x20]; int mB0; RandomIterator mB4; char pad_0xe4[0x1c]; cRZTimer m100;
    void UpdateAlarms(); bool DoStage(int); bool OnTick(int);
};
#pragma code_seg(".text$004EA150")
bool AM::OnTick(int)
{
    if (!m50)
        return true;
    int dt = m100.GetElapsedTime();
    m100.Restart();
    UpdateAlarms();
    switch (mB0) {
    case 0:
    case 1: {
        SC4Rect<int32_t> r;
        r.left = m6c >> 1; r.top = m70 >> 1; r.right = m74 >> 1; r.bottom = m78 >> 1;
        mB4.SetArea(r);
        mB4.Reset(false);
        Node* h = m2c;
        for (Node* n = h->next; n != h; n = n->next)
            n->v->Play25(&m8c);
        mB0 = 2;
    }
    case 2:
        if (!DoStage(dt))
            break;
        mB0 = 3;
    case 3: {
        Node* h = m2c;
        for (Node* n = h->next; n != h; n = n->next)
            n->v->Stop27();
        mB0 = 1;
        return true;
    }
    }
    return true;
}
#pragma code_seg()



