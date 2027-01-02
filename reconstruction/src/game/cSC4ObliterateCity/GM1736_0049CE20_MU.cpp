#include "SC4MessageIDs.h"
struct R49_0049CE20 { virtual void v0_0049CE20(); virtual void v1_0049CE20(); virtual void Release(); virtual void v3(); virtual void Stop(int); };
void F49CA70_0049CE20(unsigned, int, int, int); // 0x49ca70
struct C49_0049CE20 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0; virtual void vfn_0x5c() = 0;
    virtual void vfn_0x60() = 0; virtual void vfn_0x64() = 0; virtual void vfn_0x68() = 0;
    virtual void V27_0049CE20();
    char unknown_0x04[0x40];
    int state; // 0x44
    char pad_0x48[0x94 - 0x48];
    unsigned total; // 0x94
    R49_0049CE20 *r; // 0x98
    void Add(unsigned n);
};
#pragma code_seg(".text$0049CE20")
void C49_0049CE20::Add(unsigned n)
{
    total += n;
    if (total > 20000000 && r) { r->Stop(0); r->Release(); r = 0; }
    if (!r && state != 4) { state = 4; V27_0049CE20(); F49CA70_0049CE20(kSC4MessageCityObliterationSceneEnded, 0, 0, 0); }
}
#pragma code_seg()

