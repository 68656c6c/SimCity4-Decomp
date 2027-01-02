// f49: software rasterizer JIT assembler, integer emitters C, near misses (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"
typedef unsigned char u8_008ED7B0;
typedef unsigned int u32_008ED7B0;

// cAsm: 0x008ECCA0
// cAsm: 0x008EC190
// cAsm: 0x008ED7B0
// cAsm: 0x008ED860
// cAsm: 0x008ED900
// cAsm: 0x008EDAD0
// cAsm: 0x008EDB70
// cAsm: 0x008EDC10

#pragma code_seg(".text$008ED7B0")
void cAsm::Cmp16RR(int a, int b)
{
    sInst c_19 = cur;
    cur.Reset();
    Put(0x66);
    Put(0x3b);
    u8_008ED7B0 c_28 = b;
    Put(((a - 8) << 3) + c_28);
    cur.x3 = 1;
    cur.x0 = 0;
    u32_008ED7B0 &rd = cur.x1;
    u32_008ED7B0 &wr = cur.x2;
    rd = (1 << a) | (1 << b);
    wr = 0x10000;
    q.push_back(cur);
}
#pragma code_seg()
