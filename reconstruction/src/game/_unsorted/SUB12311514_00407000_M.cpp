// flags: game
// Sound library, MMX version: the matrix step of the MPEG audio synthesis filter, 32 subband values to 32 filter values.
// Written by hand in assembly in the original; the body and what it computes are in sc4_asm.h. The tables are the
// contents of the section LBMPEG_D.
#include "sc4_asm.h"

extern "C" extern const short DAT_00bbc000[16][16];    // cosines of the odd rows, 14 fraction bits
extern "C" extern const short DAT_00bbc200[16][16];    // cosines of the even rows

#pragma code_seg(".text$00407000")
SC4_DEFINE_SYNTHESIS_MATRIX(SynthesisMatrix, DAT_00bbc200, DAT_00bbc000)
#pragma code_seg()
