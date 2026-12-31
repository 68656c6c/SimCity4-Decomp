#include <string.h>
#include <string>
#include <list>
#include "cRZString.h"
typedef unsigned int uint32_t;

extern "C" void FUN_0090cf63_004E76E0(void *);
struct U_4E7_004E76E0 { virtual bool QueryInterface(unsigned, void **) = 0; virtual unsigned AddRef() = 0; virtual unsigned Release() = 0; };
struct R_4E7_004E76E0 { U_4E7_004E76E0 *p; ~R_4E7_004E76E0() { if (p) p->Release(); } };
struct V_4E7_004E76E0 { void *b, *e, *c; ~V_4E7_004E76E0() { if (b) FUN_0090cf63_004E76E0(b); } };
struct E_4E7_004E76E0 { ~E_4E7_004E76E0(); };   // 0x407990
struct Q_4E7_004E76E0 { int x; ~Q_4E7_004E76E0(); };   // 0x5650a0
struct L_4E7_004E76E0 { void *node; void clear(); ~L_4E7_004E76E0() { clear(); if (node) FUN_0090cf63_004E76E0(node); } };   // clear 0x4e6300
struct S_4E7_004E76E0 { void *vt; void *b, *e, *c; int rc; ~S_4E7_004E76E0() { vt = (void *)0xa80810; if (b) FUN_0090cf63_004E76E0(b); } };
struct T_4E7_004E76E0 {
    virtual ~T_4E7_004E76E0();
    char pad_u1[0x24];
    R_4E7_004E76E0 m28;
    R_4E7_004E76E0 m2c;
    R_4E7_004E76E0 m30;
    char pad_0x34[0xb4];
    E_4E7_004E76E0 me8;
    char pad_0xe9[0x5b];
    V_4E7_004E76E0 m144;
    char pad_0x150[0x8];
    V_4E7_004E76E0 m158;
    char pad_0x164[0x8];
    V_4E7_004E76E0 m16c;
    char pad_0x178[0x8];
    L_4E7_004E76E0 m180;
    Q_4E7_004E76E0 m184;
    cRZString m188;
    char pad_0x19c[0x4];
    V_4E7_004E76E0 m1a0;
    char pad_0x1ac[0x4];
    V_4E7_004E76E0 m1b0;
    char pad_0x1bc[0x4];
    V_4E7_004E76E0 m1c0;
    char pad_0x1cc[0x8];
    V_4E7_004E76E0 m1d4;
    char pad_0x1e0[0x28];
    V_4E7_004E76E0 m208;
    V_4E7_004E76E0 m214;
    char pad_0x220[0x4];
    V_4E7_004E76E0 m224;
    V_4E7_004E76E0 m230;
    char pad_0x23c[0x4];
    V_4E7_004E76E0 m240;
    V_4E7_004E76E0 m24c;
};
#pragma code_seg(".text$004E76E0")
T_4E7_004E76E0::~T_4E7_004E76E0()
{
}
#pragma code_seg()
