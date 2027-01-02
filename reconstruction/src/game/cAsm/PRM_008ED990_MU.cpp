// f49: software rasterizer JIT assembler, integer emitters, near misses (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"
typedef unsigned unsigned char u8_008ED990;
typedef unsigned int u32_008ED990;

template <class T> struct W_prmw_008ED990 { T v; W_prmw_008ED990() {} W_prmw_008ED990(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_008ED990 &operator=(T x) { v = x; return *this; } };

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

template <class T> inline T *W_addr_008ED990(T &r) { return &r; }
#pragma code_seg(".text$008ED990")
void cAsm::Op2bRR_8ED990(int a, int b)
{
    u8_008ED990 a_21;
    sInst c_134 = cur;
    cur.Reset();
    u32_008ED990 c_162 = cur.x0;
    u32_008ED990 c_91 = c_162;
    Put(0x2b);
    {
        u8_008ED990 c_52;
        c_52 = b;
        {
            a_21 = ((a - 8) << 3) + c_52;
            Put(a_21);
        }
    }
    *W_addr_008ED990(cur.x3) = 1;
    cur.x0 = 0;
    u32_008ED990 &wr = cur.x2;
    cur.x1 = (1 << b) | (1 << a);
    wr = (1 << a) | 0x10000;
    q.push_back(cur);
}
#pragma code_seg()
