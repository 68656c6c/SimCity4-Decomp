#include "SC4MessageIDs.h"
struct Prop845b { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Has(unsigned); };
struct Occ845b {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual Prop845b *GetProps(); };
struct Msg845b { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned GetType();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual unsigned F24(); virtual Occ845b *F28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual unsigned F38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual int F4c(); };
struct Tun845b {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60();
    virtual float Get(unsigned, int); };
struct Crime845b {
    void DoIdle_006a1fd0(int);
    void DoOccupantChanged_0069f260(Occ845b *, bool);
    void ReadSimulatorTunableValues_006a07a0();
    static void StaticInit_006a1450();
};
struct Msgt845b {
    char unknown_0x00[0x50];
    Tun845b *tun;
    char pad_0x54[0x88 - 0x54];
    float f88;
    unsigned char f8c;
    bool DoMessage(Msg845b *m);
};
#pragma code_seg(".text$006A21C0")
bool Msgt845b::DoMessage(Msg845b *m)
{
    unsigned t = m->GetType();
    switch (t) {
    case kSC4MessageSimIdle:
        ((Crime845b *)((char *)this - 4))->DoIdle_006a1fd0(m->F4c());
        return true;
    case kSC4MessageSimNewMonth:
        if (f8c == 6) {
            f8c = 0;
            return true;
        }
        break;
    case kSC4MessageSimNewDay:
        ((Crime845b *)((char *)this - 4))->DoIdle_006a1fd0(5);
        return true;
    case kSC4MessageInsertOccupant:
    case kSC4MessageRemoveOccupant: {
        Occ845b *o = m->F28();
        if (!o->GetProps()->Has(0x29244db)) {
            ((Crime845b *)((char *)this - 4))->DoOccupantChanged_0069f260(o, t == kSC4MessageInsertOccupant);
            return true;
        }
        break;
    }
    case 0xc53d10aa: {
        unsigned a = m->F24();
        unsigned b = m->F38();
        if (a == 0xe7e2c2db) {
            if (b == 0xc8e8f6c5) {
                ((Crime845b *)((char *)this - 4))->ReadSimulatorTunableValues_006a07a0();
                return true;
            }
        } else if (a == 0xea12f32c) {
            Crime845b::StaticInit_006a1450();
            return true;
        }
        break;
    }
    case kSC4MessageOrdinanceUpdated:
        f88 = tun->Get(0x28ed0380, 0);
        break;
    }
    return true;
}
#pragma code_seg()


