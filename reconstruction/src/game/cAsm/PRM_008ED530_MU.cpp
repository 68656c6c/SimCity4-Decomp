// f49: software rasterizer JIT assembler, integer emitters, near misses (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"
typedef unsigned char u8_008ED530;
typedef unsigned int u32_008ED530;

template <class T> struct W_prmw_008ED530 { T v; W_prmw_008ED530() {} W_prmw_008ED530(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_008ED530 &operator=(T x) { v = x; return *this; } };

// cAsm: 0x008ECCA0
// cAsm: 0x008EC190
// cAsm: 0x008ECF80
// cAsm: 0x008ED010
// cAsm: 0x008ED150
// cAsm: 0x008ED1F0
// cAsm: 0x008ED280
// cAsm: 0x008ED480
// cAsm: 0x008ED530
// cAsm: 0x008ED990

template <class T> inline T *W_addr_008ED530(T &r) { return &r; }
#pragma code_seg(".text$008ED530")
void cAsm::Op3RR_8ED530(int a, int b)
{
    u8_008ED530 a_2;
    sInst c_129 = cur;
    sInst c_95 = c_129;
    cur.Reset();
    Put(0x3);
    {
        u8_008ED530 c_79;
        u8_008ED530 c_113 = b;
        c_79 = c_113;
        a_2 = ((a - 8) << 3) + c_79;
        Put(a_2);
    }
    cur.x3 = 1;
    *W_addr_008ED530(cur.x0) = 0;
    u32_008ED530 &wr = cur.x2;
    cur.x1 = (1 << b) | (1 << a);
    wr = (1 << a) | 0x10000;
    q.push_back(cur);
}
#pragma code_seg()
