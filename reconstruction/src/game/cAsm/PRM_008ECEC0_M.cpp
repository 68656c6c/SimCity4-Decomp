// f49: software rasterizer JIT assembler, integer emitters G, near misses (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"
typedef unsigned char u8;
typedef unsigned int u32;

// cAsm: 0x008ECCA0
// cAsm: 0x008EC190
// cAsm: 0x008ECE20
// cAsm: 0x008ECEC0

#pragma code_seg(".text$008ECEC0")
void cAsm::MovRI(int a, u32 imm)
{
    cur.Reset();
    Put(a - 0x48);
    Put32(imm);
    cur.x3 = 1;
    cur.x0 = 0;
    u32 &rd = cur.x1;
    rd = 0;
    cur.x2 = 1 << a;
    q.push_back(cur);
}
#pragma code_seg()
