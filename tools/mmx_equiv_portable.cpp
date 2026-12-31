// The portable forms of sc4_asm.h, compiled without SC4_SUPPORTS_MMX (see mmx_equiv.cpp).
#undef SC4_SUPPORTS_MMX
#include "sc4_asm.h"

extern short evenRows[16][16], oddRows[16][16];
SC4_DEFINE_SYNTHESIS_MATRIX(SynthesisMatrixPortable, evenRows, oddRows)
