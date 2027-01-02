// f49: software rasterizer JIT assembler, MMX/SSE emitters H, near misses (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"
typedef unsigned char u8_008EFEC0;
typedef unsigned int u32_008EFEC0;

// cAsm: 0x008ECCA0
// cAsm: 0x008EC190
// cAsm: 0x008EFD70
// cAsm: 0x008EFE30
// cAsm: 0x008EFEC0

#pragma code_seg(".text$008EFEC0")
void cAsm::MmxMaskmovq(int a, int b)
{
    sInst c_19 = cur;
    sInst c_20 = cur;
    cur.Reset();
    Put(0xf);
    Put(0xf7);
    Put(((a - 8) << 3) + b);
    cur.x3 = 1;
    u32_008EFEC0 c_36 = cur.x0;
    cur.x0 = 2;
    u32_008EFEC0 &rd = cur.x1;
    u32_008EFEC0 &wr = cur.x2;
    rd = ((0x100 << a) | (0x100 << b)) | 0x80;
    wr = 0;
    q.push_back(cur);
}
#pragma code_seg()
