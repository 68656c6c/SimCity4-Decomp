#include "cRZString.h"
//@@block 007862B0
extern void* PTR_FUN_00ab5494_007862B0[];
template <class T> struct W_prmw_007862B0 { T v; W_prmw_007862B0() {} W_prmw_007862B0(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_007862B0 &operator=(T x) { v = x; return *this; } };
#include <string.h>
#include <string>
#include <list>
typedef unsigned int uint32_t;

typedef unsigned int uint32_t;
#define FLD(t, o) (*(t *)((char *)this + (o)))
#include <new>
#define VF(t, o) (*(t *)((char *)this + (o)))

struct SubBudgetHdr_007862B0 {
    void** vt; int m4; char m8;
    int mc, m10, m14, m18, m1c, m20;
    int pad24;
    int a28[25];
    W_prmw_007862B0<unsigned> pad8c;
    int a90[7];
    long padac;
    int mb0, mb4;
    __forceinline SubBudgetHdr_007862B0() {
        vt = PTR_FUN_00ab5494_007862B0;
        m4 = 0; m8 = 0;
        mc = 0; m10 = 0; m14 = 0; m18 = 0; m1c = 0; m20 = 0;
        a28[0] = 0; a28[1] = 0; a28[2] = 0; a28[3] = 0; a28[4] = 0;
        a28[5] = 0; a28[6] = 0; a28[7] = 0; a28[8] = 0; a28[9] = 0;
        a28[10] = 0; a28[11] = 0; a28[12] = 0; a28[13] = 0; a28[14] = 0;
        a28[15] = 0; a28[16] = 0; a28[17] = 0; a28[18] = 0; a28[19] = 0;
        a28[20] = 0; a28[21] = 0; a28[22] = 0; a28[23] = 0; a28[24] = 0;
        a90[0] = 0; a90[1] = 0; a90[2] = 0; a90[3] = 0; a90[4] = 0; a90[5] = 0; a90[6] = 0;
        mb0 = 1; mb4 = 0;
    }
};
struct SLStr_007862B0 : cRZString { int ext[3]; SLStr_007862B0(uint32_t a, uint32_t b, int c); };   // ctor 0x00603580
struct LNode_007862B0 { LNode_007862B0* next; LNode_007862B0* prev; };
struct NList_007862B0 {
    LNode_007862B0* head;
    LNode_007862B0* FUN_00420fd0_007862B0(unsigned n, int v);
    __forceinline NList_007862B0() {
        head = 0;
        LNode_007862B0* n = FUN_00420fd0_007862B0(1, 0);
        n->next = n;
        n->prev = n;
        head = n;
    }
};
struct SubBudget_007862B0 : SubBudgetHdr_007862B0 {
    cRZString v1, v2, v3, v4, v5;
    int m11c_007862B0, m120_007862B0, m124_007862B0, m128_007862B0;
    char m12c_007862B0;
    NList_007862B0 m130;
    SubBudget_007862B0();
};
#pragma code_seg(".text$007862B0")
SubBudget_007862B0::SubBudget_007862B0() : m11c_007862B0(0), m120_007862B0(0), m124_007862B0(0), m128_007862B0(0), m12c_007862B0(0)
{
    v5 = SLStr_007862B0(0x6a3ff01c, 0x8a5796d1, 1);
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/game/cSC4SubBudgetWindow/GM1783_007862B0_MU.cpp
