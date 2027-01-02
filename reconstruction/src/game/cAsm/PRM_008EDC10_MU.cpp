// f49: software rasterizer JIT assembler, integer emitters C, near misses (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"
typedef unsigned char u8_008EDC10;
typedef unsigned int u32_008EDC10;

// cAsm: 0x008ECCA0
// cAsm: 0x008EC190
// cAsm: 0x008ED7B0
// cAsm: 0x008ED860
// cAsm: 0x008ED900
// cAsm: 0x008EDAD0
// cAsm: 0x008EDB70
// cAsm: 0x008EDC10

#pragma code_seg(".text$008EDC10")
void cAsm::OpC1RI_8EDC10(int a, u8_008EDC10 imm)
{
    cur.Reset();
    Put(0xc1);
    u8_008EDC10 a_48 = a - 0x40;
    Put(a_48);
    Put(imm);
    cur.x3 = 1;
    u32_008EDC10 c_7 = cur.x0;
    u32_008EDC10 c_24 = cur.x0;
    cur.x0 = 0;
    u32_008EDC10 &rd = cur.x1;
    u32_008EDC10 &wr = cur.x2;
    rd = 1 << a;
    wr = (1 << a) | 0x10000;
    q.push_back(cur);
}
#pragma code_seg()
