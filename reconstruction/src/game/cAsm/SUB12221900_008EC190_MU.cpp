// f49: software rasterizer JIT assembler, integer emitters D (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"
typedef unsigned char u8_008EC190;
typedef unsigned int u32_008EC190;

// cAsm: 0x008ECCA0
// cAsm: 0x008EC190
// cAsm: 0x008EDCB0
// cAsm: 0x008EDDB0
// cAsm: 0x008EDE40
// cAsm: 0x008EDD30

#pragma code_seg(".text$008EC190")
void cAsm::EmitOp(u8_008EC190 op, u8_008EC190 reg, const sEnc *e)
{
    Put(op);
    u8_008EC190 modrm = e->modrm;
    Put(modrm | reg);
    for (int i = 0; i < e->n; i++)
    {
        Put(e->bytes[i]);
    }
}
#pragma code_seg()
