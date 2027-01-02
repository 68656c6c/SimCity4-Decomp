#include "SC4MessageIDs.h"
struct Tgt80_005F26F0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool S3(void*); };
struct Msg80_005F26F0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual unsigned GetType();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34();
    virtual unsigned S14();
    virtual Tgt80_005F26F0** S15();
};
struct I2_80_005F26F0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70();
    virtual void S29(int);
    virtual void vfn_0x78();
    virtual void S31(int);
    virtual bool S32(int);
};
struct G80_005F26F0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void S28(void*); virtual void S29(void*); };
extern G80_005F26F0* g_p80_005F26F0;
struct Full80_005F26F0 { void RebuildModel(); void DoAnimationTick(unsigned); };
struct Pylon80_005F26F0 {
    int vp;
    I2_80_005F26F0 i2;
    char pad_0x8[0x3c - 8];
    int* vbptr;
    char pad_0x40[0x64 - 0x40];
    unsigned char flag64;
    bool DoMessage(Msg80_005F26F0* m);
};

#pragma code_seg(".text$005F26F0")
bool Pylon80_005F26F0::DoMessage(Msg80_005F26F0* m)
{
    Full80_005F26F0* full;
    switch (m->GetType()) {
    case kSC4MessagePostCityInit:
        ((Full80_005F26F0*)((char*)this - 4))->RebuildModel();
        break;
    case kSC4MessagePostViewFilterChange: {
        Tgt80_005F26F0** t = m->S15();
        full = (Full80_005F26F0*)((char*)this - 4);
        if ((*t)->S3(full ? (void*)&i2 : 0)) {
            if (!i2.S32(2)) {
                i2.S29(2);
                g_p80_005F26F0->S28(!full ? 0 : (void*)((char*)&vbptr + vbptr[1]));
                break;
            }
        } else {
            if (i2.S32(2)) {
                i2.S31(2);
                g_p80_005F26F0->S29(!full ? 0 : (void*)((char*)&vbptr + vbptr[1]));
                break;
            }
        }
        break;
    }
    case kSC4MessageAnimationTick:
        ((Full80_005F26F0*)((char*)this - 4))->DoAnimationTick(m->S14() / 1000);
        break;
    case kSC4MessageViewZRChange3:
        flag64 = 1;
        break;
    }
    return true;
}
#pragma code_seg()
