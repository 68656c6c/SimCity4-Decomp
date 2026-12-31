#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cIGZString.h"
#include <vector>
#include "cRZString.h"
extern "C" void FUN_0090cf63_0047DC20(void *);
extern char PTR_FUN_00a8d888[], PTR_FUN_00a8d808[], PTR_FUN_00a8d7f4[], PTR_FUN_00a80810_0047DC20[];
struct U47_0047DC20 { virtual void a0_0047DC20(); virtual void a1_0047DC20(); virtual void Release(); };
struct Ref47_0047DC20 { U47_0047DC20 *p; ~Ref47_0047DC20() { if (p) p->Release(); } };
struct Buf47_0047DC20 { void *b, *e, *c; ~Buf47_0047DC20() { if (b) FUN_0090cf63_0047DC20(b); } };
struct Str47_0047DC20 { void *vt; void *b, *e, *c; int rc; ~Str47_0047DC20() { vt = PTR_FUN_00a80810_0047DC20; if (b) FUN_0090cf63_0047DC20(b); } };
struct B47_0047DC20 { char pad_0xad[0x134]; ~B47_0047DC20(); };
struct D47_0047DC20 : B47_0047DC20 {
    Ref47_0047DC20 r134, r138, r13c, r140, r144, r148, r14c, r150, r154, r158, r15c, r160;
    char pad_0x164[0x174 - 0x164];
    cRZString s;
    char pad_0x188[0x190 - 0x188];
    Ref47_0047DC20 r190;
    char pad_0x194[0x1a0 - 0x194];
    Buf47_0047DC20 v1a0;
    char pad_0x1ac[0x1c4 - 0x1ac];
    Buf47_0047DC20 v1c4;
    Buf47_0047DC20 v1d0;
    ~D47_0047DC20();
};
#pragma code_seg(".text$0047DC20")
D47_0047DC20::~D47_0047DC20()
{
    *(void **)this = PTR_FUN_00a8d888;
    *(void **)((char *)this + 0xd8) = PTR_FUN_00a8d808;
    *(void **)((char *)this + 0x128) = PTR_FUN_00a8d7f4;
}
#pragma code_seg()
