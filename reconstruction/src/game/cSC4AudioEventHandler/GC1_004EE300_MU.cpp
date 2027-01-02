#include "gzcom.h"
#include "SC4MessageIDs.h"
typedef unsigned int uint;
struct IMsg_004EE300 : cIGZUnknown { virtual void vfn_0x0c(); virtual uint Id(); };
struct IData_004EE300 : cIGZUnknown {
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c();
    virtual char s8(); virtual int s9();
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual cIGZUnknown *s32(); };
struct ISnd_004EE300 : cIGZUnknown {
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c();
    virtual void s12(cIGZUnknown *); virtual void s13(uint, uint, void **, uint, cIGZUnknown *, int, int); };
struct WPtr_004EE300 { cIGZUnknown *p; void FUN_004f20c0(cIGZUnknown *); void **FUN_004f20a0(); };
#define rel(p) do { cIGZUnknown *rp_ = (p); if (rp_) rp_->Release(); } while (0)
struct H { char pad_u1[0x14]; ISnd_004EE300 *m14; unsigned char HandleDispatchManagerMessages(IMsg_004EE300 *); };
#pragma code_seg(".text$004EE300")
unsigned char H::HandleDispatchManagerMessages(IMsg_004EE300 *msg)
{
    if (!msg)
    {
        return 0;
    }
    IData_004EE300 *d = 0;
    msg->QueryInterface(0x65297976, (void **)&d);
    if (d == 0)
    {
        return 0;
    }
    if (!m14)
    {
        rel(d);
        return 0;
    }
    if (!d->s8())
    {
        rel(d);
        return 0;
    }
    int kind = d->s9();
    cIGZUnknown *w = d->s32();
    uint snd;
    switch (msg->Id())
    {
        case 0x894671f6:
        switch (kind)
        {
            case 0:
            case 1:
            case 5:
            case 6:
            snd = 0x9c66951;
            goto play;
        }
        break;
        case kSC4MessageTypeDispatchFollow:
        {
            WPtr_004EE300 x;
            x.FUN_004f20c0(d->s32());
            if (!x.p)
            {
                rel(d);
                return 0;
            }
            WPtr_004EE300 y;
            y.p = 0;
            cIGZUnknown * c_30 = x.p;
            if (!c_30->QueryInterface(0xc9b6d7d6, y.FUN_004f20a0()))
            {
                rel(y.p);
                c_30->Release();
                rel(d);
                return 0;
            }
            cIGZUnknown * c_31 = y.p;
            rel(c_31);
            c_30->Release();
            break;
        }
        case kSC4MessageTypeDispatchActivate:
        {
            WPtr_004EE300 x;
            x.FUN_004f20c0(d->s32());
            if (!x.p)
            {
                rel(d);
                return 0;
            }
            WPtr_004EE300 y;
            y.p = 0;
            cIGZUnknown * c_30 = x.p;
            if (!c_30->QueryInterface(0xc9b6d7d6, y.FUN_004f20a0()))
            {
                rel(y.p);
                c_30->Release();
                rel(d);
                return 0;
            }
            cIGZUnknown * c_31 = y.p;
            rel(c_31);
            c_30->Release();
            break;
        }
        case 0xe94671eb:
        switch (kind)
        {
            case 0:
            case 1:
            case 5:
            case 6:
            snd = 0x29d99e9e;
            play:
            if (w)
            {
                ISnd_004EE300 *s = m14;
                WPtr_004EE300 z;
                z.p = 0;
                s->s13(0xea451903, 0x5b523ba4, z.FUN_004f20a0(), snd, w, 0, 0);
                m14->s12(z.p);
                rel(z.p);
            }
        }
        break;
    }
    rel(d);
    return 1;
}
#pragma code_seg()
